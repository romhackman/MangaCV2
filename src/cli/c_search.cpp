#include "c_search.h"

#include <cctype>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "search.h"

namespace fs = std::filesystem;

namespace search_cli
{
    namespace
    {
        constexpr const char* kLastSearchPath = "data/last_search.json";
        constexpr const char* kSelectedMangaPath = "data/selected_manga.json";

        bool saveResultsToJson(
            const std::string& query,
            bool localMode,
            const std::vector<SearchResult>& results
        )
        {
            try
            {
                const fs::path outPath(kLastSearchPath);
                if (!outPath.parent_path().empty())
                {
                    fs::create_directories(outPath.parent_path());
                }

                nlohmann::json items = nlohmann::json::array();
                for (std::size_t i = 0; i < results.size(); ++i)
                {
                    items.push_back({
                        {"index", i + 1},
                        {"identifier", results[i].identifier},
                        {"url", results[i].url}
                    });
                }

                const nlohmann::json doc = {
                    {"query", query},
                    {"local_mode", localMode},
                    {"results", items}
                };

                std::ofstream out(outPath, std::ios::out | std::ios::trunc);
                if (!out.is_open())
                    return false;

                out << doc.dump(2) << '\n';
                return out.good();
            }
            catch (...)
            {
                return false;
            }
        }

        bool saveSelectedToJson(std::size_t index, const nlohmann::json& item)
        {
            try
            {
                const fs::path outPath(kSelectedMangaPath);
                if (!outPath.parent_path().empty())
                {
                    fs::create_directories(outPath.parent_path());
                }

                const nlohmann::json doc = {
                    {"index", index},
                    {"identifier", item.value("identifier", "")},
                    {"url", item.value("url", "")}
                };

                std::ofstream out(outPath, std::ios::out | std::ios::trunc);
                if (!out.is_open())
                    return false;

                out << doc.dump(2) << '\n';
                return out.good();
            }
            catch (...)
            {
                return false;
            }
        }

        bool parsePositiveIndex(const std::string& str, std::size_t& outIndex)
        {
            if (str.empty())
                return false;

            for (unsigned char ch : str)
            {
                if (!std::isdigit(ch))
                    return false;
            }

            try
            {
                const unsigned long long val = std::stoull(str);
                if (val == 0)
                    return false;

                outIndex = static_cast<std::size_t>(val);
                return true;
            }
            catch (...)
            {
                return false;
            }
        }

        void printResultsAndSelectHint(
            const std::vector<SearchResult>& results,
            const std::string& query,
            bool localMode
        )
        {
            std::cout << results.size()
                      << (localMode ? " resultat(s) local(aux) pour \"" : " resultat(s) pour \"")
                      << query << "\" :\n";

            for (std::size_t idx = 0; idx < results.size(); ++idx)
            {
                std::cout << "  [" << (idx + 1) << "] "
                          << results[idx].identifier
                          << " -> "
                          << results[idx].url
                          << '\n';
            }

            if (!results.empty())
            {
                std::cout << "\nPour choisir un resultat et lancer la recherche des chapitres :\n"
                          << "  mangacv2-cli.exe -sl <chiffre>  (ex: mangacv2-cli.exe -sl 1)\n";
            }
        }
    }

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

            printResultsAndSelectHint(results, query, true);

            if (!results.empty() && !saveResultsToJson(query, true, results))
            {
                std::cerr << "[Avertissement] Impossible de sauvegarder les resultats dans "
                          << kLastSearchPath << ".\n";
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

        printResultsAndSelectHint(results, query, false);

        if (!results.empty() && !saveResultsToJson(query, false, results))
        {
            std::cerr << "[Avertissement] Impossible de sauvegarder les resultats dans "
                      << kLastSearchPath << ".\n";
        }

        return 0;
    }

    int selectResult(int argc, char* argv[], int flagIndex)
    {
        if (flagIndex + 1 >= argc)
        {
            std::cerr << "[Erreur] Veuillez specifier un numero apres -sl (ex: -sl 1).\n";
            return 1;
        }

        std::size_t choice = 0;
        if (!parsePositiveIndex(argv[flagIndex + 1], choice))
        {
            std::cerr << "[Erreur] Numero invalide : \"" << argv[flagIndex + 1] << "\".\n";
            return 1;
        }

        std::ifstream in(kLastSearchPath);
        if (!in.is_open())
        {
            std::cerr << "[Erreur] Aucune recherche recente trouvee (" << kLastSearchPath
                      << "). Lancez d'abord -f ou -f -local.\n";
            return 1;
        }

        nlohmann::json doc;
        try
        {
            in >> doc;
        }
        catch (...)
        {
            std::cerr << "[Erreur] Fichier de resultats corrompu : " << kLastSearchPath << ".\n";
            return 1;
        }

        if (!doc.contains("results") || !doc["results"].is_array() || doc["results"].empty())
        {
            std::cerr << "[Erreur] Aucun resultat disponible dans " << kLastSearchPath << ".\n";
            return 1;
        }

        const auto& results = doc["results"];
        if (choice > results.size())
        {
            std::cerr << "[Erreur] Choix hors limites (" << choice << " / " << results.size() << ").\n";
            return 1;
        }

        const auto& selected = results[choice - 1];
        const std::string identifier = selected.value("identifier", "");
        const std::string url = selected.value("url", "");

        std::cout << "Resultat [" << choice << "] selectionne :\n"
                  << "  Identifiant : " << identifier << '\n'
                  << "  URL         : " << url << '\n';

        if (!saveSelectedToJson(choice, selected))
        {
            std::cerr << "[Avertissement] Impossible d'enregistrer la selection dans "
                      << kSelectedMangaPath << ".\n";
        }

        return 0;
    }
}