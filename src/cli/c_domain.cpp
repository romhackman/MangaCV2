#include "c_domain.h"

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "domain.h"
#include "platform.h"
#include "task.h"

namespace fs = std::filesystem;

namespace
{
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

    void printNewLogs(const Logger& logger, std::size_t& printedCount)
    {
        const std::vector<std::string> allLines = splitLines(logger.full());

        for (std::size_t i = printedCount; i < allLines.size(); ++i)
        {
            std::cout << allLines[i] << '\n';
        }

        printedCount = allLines.size();
        std::cout.flush();
    }
}

namespace domaine_cli
{
    Options parseArgs(int argc, char* argv[])
    {
        Options opts;

        for (int i = 1; i < argc; ++i)
        {
            const std::string arg = argv[i];

            if (arg == "-r")
                opts.resolve = true;
            else if (arg == "-d")
                opts.domain = true;
        }

        return opts;
    }

    bool printDomainJson(const std::string& relativePath)
    {
        const fs::path filePath = platform::pathFromUtf8(relativePath);
        std::ifstream file(filePath, std::ios::binary);

        if (!file)
        {
            std::cerr
                << "[Erreur] Impossible d'ouvrir "
                << platform::pathToUtf8(filePath) << '\n';
            return false;
        }

        std::cout << file.rdbuf();

        if (!std::cout)
        {
            std::cerr << "[Erreur] Impossible de lire le fichier JSON.\n";
            return false;
        }

        return true;
    }

    int runResolve(const std::atomic<bool>& interrupted)
    {
        Task task;
        std::string resolvedExt;
        bool cancelledBySignal = false;

        task.start([&resolvedExt](TaskContext& ctx, std::string& error) -> bool
        {
            if (ctx.cancelled())
            {
                error = "Operation annulee.";
                return false;
            }

            return domain::resolve(ctx, resolvedExt, error);
        });

        std::size_t printedCount = 0;

        while (task.busy())
        {
            if (interrupted.load() && !cancelledBySignal)
            {
                cancelledBySignal = true;
                std::cout << "\nAnnulation demandee...\n";
                task.cancel();
                break;
            }

            printNewLogs(task.log(), printedCount);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        while (task.busy())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }

        task.poll();
        printNewLogs(task.log(), printedCount);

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

        std::cout
            << "[OK] Extension : "
            << resolvedExt
            << " ("
            << domain::baseUrl()
            << ")\n";

        return 0;
    }
}