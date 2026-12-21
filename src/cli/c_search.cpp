#include "c_search.h"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "search.h"

namespace search_cli
{
    int run(int argc, char* argv[], int flagIndex, std::atomic<bool>& interrupted)
    {
        bool localMode = false;
        int queryStart = flagIndex + 1;

        if (queryStart < argc && std::string(argv[queryStart]) == "-local")
        {
            localMode = true;
            ++queryStart;
        }

        std::string query;

        for (int j = queryStart; j < argc; ++j)
        {
            if (!query.empty())
                query += ' ';

            query += argv[j];
        }

        if (query.empty())
        {
            std::cerr << "[Erreur] Veuillez specifier un nom d'anime apres -f"
                      << (localMode ? " -local" : "") << ".\n";

            return 1;
        }

        // ======================================================
        // RECHERCHE LOCALE
        // ======================================================

        if (localMode)
        {
            nlohmann::json scans;

            if (!search::loadIndex(scans))
            {
                std::cerr << "[Erreur] Impossible de charger l'index local.\n";
                return 1;
            }

            const std::vector<SearchResult> results =
                search::local(scans, query);

            std::cout << results.size()
                      << " resultat(s) local(aux) pour \""
                      << query << "\" :\n";

            for (std::size_t idx = 0; idx < results.size(); ++idx)
            {
                std::cout << "  [" << (idx + 1) << "] "
                          << results[idx].identifier
                          << " -> "
                          << results[idx].url
                          << '\n';
            }

            return 0;
        }

        // ======================================================
        // RECHERCHE EN LIGNE
        // ======================================================

        Logger logger;
        Progress progress;

        TaskContext ctx{
            logger,
            progress,
            interrupted
        };

        std::vector<SearchResult> results;
        std::string error;

        if (!search::byTitle(ctx, query, results, error))
        {
            std::cerr << "[Erreur] " << error << '\n';
            return 1;
        }

        std::cout << results.size()
                  << " resultat(s) pour \""
                  << query << "\" :\n";

        for (std::size_t idx = 0; idx < results.size(); ++idx)
        {
            std::cout << "  [" << (idx + 1) << "] "
                      << results[idx].identifier
                      << " -> "
                      << results[idx].url
                      << '\n';
        }

        return 0;
    }
}