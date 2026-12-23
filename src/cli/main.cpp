#include <atomic>
#include <csignal>
#include <filesystem>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "config.h"
#include "c_chapter.h"
#include "c_domain.h"
#include "c_download.h"
#include "c_help.h"
#include "c_search.h"
#include "c_sitemap.h"
#include "c_storage.h"
#include "c_update.h"

namespace fs = std::filesystem;

namespace
{
    std::atomic<bool> g_interrupted{false};

    void handleSigint(int)
    {
        g_interrupted.store(true);
    }

    // Recupere le dossier exact contenant l'executable
    bool setExeDirectory()
    {
        try
        {
#ifdef _WIN32
            std::vector<wchar_t> buffer(32768);

            DWORD length = GetModuleFileNameW(
                nullptr,
                buffer.data(),
                static_cast<DWORD>(buffer.size())
            );

            if (length == 0 || length >= buffer.size())
                return false;

            fs::path exePath(
                std::wstring(buffer.data(), length)
            );
#else
            std::vector<char> buffer(4096);

            ssize_t length = readlink(
                "/proc/self/exe",
                buffer.data(),
                buffer.size()
            );

            if (length <= 0 ||
                static_cast<size_t>(length) >= buffer.size())
                return false;

            fs::path exePath(
                std::string(buffer.data(), static_cast<size_t>(length))
            );
#endif

            fs::path exeDirectory = exePath.parent_path();

            if (exeDirectory.empty() || !fs::exists(exeDirectory))
                return false;

            fs::current_path(exeDirectory);

            return true;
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
    // Gestion prioritaire de -h / --help et -v / --version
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

    // Sauvegarde le dossier depuis lequel la commande a ete lancee
    fs::path launchDirectory;
    try
    {
        launchDirectory = fs::current_path();
    }
    catch (...)
    {
        launchDirectory.clear();
    }

    // Se positionne dans le dossier du .exe
    if (!setExeDirectory())
    {
        std::cerr
            << "[Erreur] Impossible de trouver le dossier de l'executable.\n";

        return 1;
    }

    if (launchDirectory.empty())
    {
        launchDirectory = fs::current_path();
    }

    // Gestion de CTRL+C
    std::signal(SIGINT, handleSigint);

    // ======================================================
    // COMMANDE -sitemap
    // ======================================================

    for (int i = 1; i < argc; ++i)
    {
        if (std::string(argv[i]) == "-sitemap")
        {
            return sitemap_cli::run(g_interrupted);
        }
    }

    // ======================================================
    // COMMANDES -f <nom> et -f -local <nom>
    // ======================================================

    for (int i = 1; i < argc; ++i)
    {
        if (std::string(argv[i]) == "-f")
        {
            return search_cli::run(argc, argv, i, g_interrupted);
        }
    }

    // ======================================================
    // COMMANDE -sl <chiffre> (selection + recherche chapitres)
    // ======================================================

    for (int i = 1; i < argc; ++i)
    {
        if (std::string(argv[i]) == "-sl")
        {
            const int status = search_cli::selectResult(argc, argv, i);
            if (status != 0)
            {
                return status;
            }
            return chapter_cli::run(g_interrupted);
        }
    }

    // ======================================================
    // COMMANDE -clear (nettoie data/ sauf domaine.json)
    // ======================================================

    for (int i = 1; i < argc; ++i)
    {
        if (std::string(argv[i]) == "-clear")
        {
            return storage_cli::clearDataExceptDomain();
        }
    }

    // ======================================================
    // COMMANDE -ch [1, 5, 9 | 15^25]
    // ======================================================

    for (int i = 1; i < argc; ++i)
    {
        if (std::string(argv[i]) == "-ch")
        {
            std::string selectionSpec;
            for (int j = i + 1; j < argc; ++j)
            {
                if (!selectionSpec.empty())
                    selectionSpec += ',';
                selectionSpec += argv[j];
            }
            return chapter_cli::run(g_interrupted, selectionSpec);
        }
    }

    // ======================================================
    // COMMANDE update
    // ======================================================

    for (int i = 1; i < argc; ++i)
    {
        if (std::string(argv[i]) == "update")
        {
            return update_cli::run();
        }
    }

    // ======================================================
    // COMMANDE -dc [-o <destination>]
    // ======================================================

    for (int i = 1; i < argc; ++i)
    {
        if (std::string(argv[i]) == "-dc")
        {
            return download_cli::run(argc, argv, i, launchDirectory, g_interrupted);
        }
    }

    // Lecture des options -r et -d
    const domaine_cli::Options opts = domaine_cli::parseArgs(argc, argv);

    // Affichage du JSON (prioritaire sur -r)
    if (opts.domain)
    {
        return domaine_cli::printDomainJson() ? 0 : 1;
    }

    // Affiche le dossier de travail
    std::cout << "Dossier de travail : "
              << fs::current_path().string()
              << "\n\n";

    // Verification des arguments
    if (!opts.resolve)
    {
        cli::printHelp(argc > 0 ? argv[0] : nullptr);
        return 1;
    }

    return domaine_cli::runResolve(g_interrupted);
}