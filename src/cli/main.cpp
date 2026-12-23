#include <atomic>
#include <csignal>
#include <exception>
#include <filesystem>
#include <iostream>
#include <string>
#include <string_view>

#include "config.h"
#include "c_chapter.h"
#include "c_domain.h"
#include "c_download.h"
#include "c_help.h"
#include "c_search.h"
#include "c_sitemap.h"
#include "c_storage.h"
#include "c_update.h"
#include "http.h"
#include "platform.h"

namespace fs = std::filesystem;

namespace
{
    std::atomic<bool> g_interrupted{false};

    void handleSigint(int)
    {
        g_interrupted.store(true);
    }

    // Se positionne dans le dossier contenant l'executable
    bool setExeDirectory()
    {
        try
        {
            const fs::path exeDirectory = platform::exeDir();
            if (exeDirectory.empty())
                return false;

            std::error_code ec;
            if (!fs::exists(exeDirectory, ec) || !fs::is_directory(exeDirectory, ec))
                return false;

            fs::current_path(exeDirectory, ec);
            return !ec;
        }
        catch (const std::exception& e)
        {
            std::cerr << "[Erreur] " << e.what() << '\n';
            return false;
        }
    }
}

// ==========================================================
// MAIN
// ==========================================================

int main(int argc, char* argv[])
{
    for (int i = 1; i < argc; ++i)
    {
        if (cli::isHelpFlag(argv[i]))
        {
            cli::printHelp(argc > 0 ? argv[0] : nullptr);
            return 0;
        }

        const std::string_view arg(argv[i]);
        if (arg == "-v" || arg == "--version")
        {
            std::cout << "mangacv2-cli " << cfg::CLI_VERSION << '\n';
            return 0;
        }
    }

    platform::attachParentConsole();

    fs::path launchDirectory;
    try
    {
        launchDirectory = fs::current_path();
    }
    catch (...)
    {
        launchDirectory.clear();
    }

    if (!setExeDirectory())
    {
        std::cerr
            << "[Erreur] Impossible de trouver le dossier de l'executable.\n";
        return 1;
    }

    if (launchDirectory.empty())
    {
        std::error_code ec;
        launchDirectory = fs::current_path(ec);
    }

    std::signal(SIGINT, handleSigint);

    http::globalInit();
    int exitCode = 0;

    bool handled = false;

    for (int i = 1; i < argc && !handled; ++i)
    {
        if (std::string_view(argv[i]) == "-sitemap")
        {
            exitCode = sitemap_cli::run(g_interrupted);
            handled = true;
        }
    }

    for (int i = 1; i < argc && !handled; ++i)
    {
        if (std::string_view(argv[i]) == "-f")
        {
            exitCode = search_cli::run(argc, argv, i, g_interrupted);
            handled = true;
        }
    }

    for (int i = 1; i < argc && !handled; ++i)
    {
        if (std::string_view(argv[i]) == "-sl")
        {
            const int status = search_cli::selectResult(argc, argv, i);
            exitCode = (status != 0) ? status : chapter_cli::run(g_interrupted);
            handled = true;
        }
    }

    for (int i = 1; i < argc && !handled; ++i)
    {
        if (std::string_view(argv[i]) == "-clear")
        {
            exitCode = storage_cli::clearDataExceptDomain();
            handled = true;
        }
    }

    for (int i = 1; i < argc && !handled; ++i)
    {
        if (std::string_view(argv[i]) == "-ch")
        {
            std::string selectionSpec;
            for (int j = i + 1; j < argc; ++j)
            {
                if (!selectionSpec.empty())
                    selectionSpec += ',';
                selectionSpec += argv[j];
            }
            exitCode = chapter_cli::run(g_interrupted, selectionSpec);
            handled = true;
        }
    }

    for (int i = 1; i < argc && !handled; ++i)
    {
        if (std::string_view(argv[i]) == "update")
        {
            exitCode = update_cli::run();
            handled = true;
        }
    }

    for (int i = 1; i < argc && !handled; ++i)
    {
        if (std::string_view(argv[i]) == "-dc")
        {
            exitCode = download_cli::run(argc, argv, i, launchDirectory, g_interrupted);
            handled = true;
        }
    }

    if (!handled)
    {
        const domaine_cli::Options opts = domaine_cli::parseArgs(argc, argv);

        if (opts.domain)
        {
            exitCode = domaine_cli::printDomainJson() ? 0 : 1;
        }
        else
        {
            std::cout << "Dossier de travail : "
                      << platform::pathToUtf8(fs::current_path())
                      << "\n\n";

            if (!opts.resolve)
            {
                cli::printHelp(argc > 0 ? argv[0] : nullptr);
                exitCode = 1;
            }
            else
            {
                exitCode = domaine_cli::runResolve(g_interrupted);
            }
        }
    }

    http::globalCleanup();
    return exitCode;
}