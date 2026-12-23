
#include "c_sitemap.h"

#include "sitemap.h"

#include <fstream>
#include <iostream>
#include <exception>

#include <nlohmann/json.hpp>

namespace sitemap_cli
{
    int run(std::atomic<bool>& interrupted)
    {
        Logger logger;
        Progress progress;

        TaskContext ctx{
            logger,
            progress,
            interrupted
        };

        std::string error;

        std::cout << "Construction de la base sitemap...\n\n";

        if (!sitemap::buildIndex(ctx, error))
        {
            std::cerr << "\n[Erreur] " << error << '\n';
            return 1;
        }

        std::cout << "\n[OK] Base sitemap construite avec succes.\n";

        // ==============================================
        // STATISTIQUES DE LA BASE
        // ==============================================

        std::ifstream file("data/heritage.json");

        if (!file)
        {
            std::cerr
                << "[Erreur] Impossible de lire data/heritage.json\n";
            return 1;
        }

        try
        {
            nlohmann::json data;
            file >> data;

            size_t mangaCount = 0;
            size_t scanCount = 0;

            if (data.contains("scan") && data["scan"].is_object())
            {
                mangaCount = data["scan"].size();

                for (const auto& [manga, scans] : data["scan"].items())
                {
                    if (scans.is_array())
                        scanCount += scans.size();
                }
            }

            std::cout << "\n";
            std::cout << "========== STATISTIQUES ==========\n";
            std::cout << "Mangas indexes : " << mangaCount << '\n';
            std::cout << "Scans indexes  : " << scanCount << '\n';
            std::cout << "==================================\n";
        }
        catch (const std::exception& e)
        {
            std::cerr
                << "[Erreur] Lecture des statistiques : "
                << e.what() << '\n';
            return 1;
        }

        return 0;
    }
}
