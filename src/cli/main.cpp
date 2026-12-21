
#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>
#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "domain.h"
#include "task.h"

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

    std::vector<std::string> splitLines(const std::string& text)
    {
        std::vector<std::string> lines;
        std::istringstream iss(text);
        std::string line;

        while (std::getline(iss, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            lines.push_back(line);
        }

        return lines;
    }

    void printNewLogs(const Logger& logger, size_t& printedCount)
    {
        const std::vector<std::string> allLines =
            splitLines(logger.full());

        for (size_t i = printedCount; i < allLines.size(); ++i)
        {
            std::cout << allLines[i] << '\n';
        }

        printedCount = allLines.size();
        std::cout.flush();
    }

    void printUsage(const char* progName)
    {
        std::cerr
            << "Usage : " << (progName ? progName : "programme") << " -r\n"
            << "  -r    Resout le domaine courant et met a jour la configuration.\n";
    }
}

// ==========================================================
// MAIN
// ==========================================================

int main(int argc, char* argv[])
{
    // Se positionne dans le dossier du .exe
    if (!setExeDirectory())
    {
        std::cerr
            << "[Erreur] Impossible de trouver le dossier de l'executable.\n";
        return 1;
    }

    // Affiche le dossier de travail
    std::cout << "Dossier de travail : "
              << fs::current_path().string()
              << "\n\n";

    // Lecture des arguments
    bool resolveFlag = false;

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];

        if (arg == "-r")
            resolveFlag = true;
    }

    if (!resolveFlag)
    {
        printUsage(argc > 0 ? argv[0] : nullptr);
        return 1;
    }

    // Gestion de CTRL+C
    std::signal(SIGINT, handleSigint);

    Task task;
    std::string resolvedExt;
    bool cancelledBySignal = false;

    // Demarrage de la resolution
    task.start([&resolvedExt](TaskContext& ctx, std::string& error) -> bool
    {
        if (ctx.cancelled())
        {
            error = "Operation annulee.";
            return false;
        }

        return domain::resolve(ctx, resolvedExt, error);
    });

    size_t printedCount = 0;

    // Affichage des logs pendant l'execution
    while (task.busy())
    {
        if (g_interrupted.load() && !cancelledBySignal)
        {
            cancelledBySignal = true;

            std::cout << "\nAnnulation demandee...\n";

            task.cancel();
            break;
        }

        printNewLogs(task.log(), printedCount);

        std::this_thread::sleep_for(
            std::chrono::milliseconds(50)
        );
    }

    // Attend la fin du thread
    while (task.busy())
    {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(20)
        );
    }

    // Recupere le resultat final
    task.poll();

    printNewLogs(task.log(), printedCount);

    // Gestion des erreurs
    if (!task.succeeded())
    {
        std::cerr
            << "[Erreur] "
            << (task.error().empty()
                ? "Echec de la resolution du domaine."
                : task.error())
            << '\n';

        return 1;
    }

    // Resultat
    std::cout
        << "[OK] Extension : "
        << resolvedExt
        << " ("
        << domain::baseUrl()
        << ")\n";

    return 0;
}
