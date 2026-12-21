#include "c_storage.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

namespace
{
    std::string toLowerAscii(std::string value)
    {
        std::transform(
            value.begin(),
            value.end(),
            value.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); }
        );
        return value;
    }
}

namespace storage_cli
{
    int clearDataExceptDomain()
    {
        const fs::path dataDir = fs::path("data");

        std::error_code ec;
        if (!fs::exists(dataDir, ec))
        {
            std::cout << "[Info] Le dossier \"data\" n'existe pas, rien a supprimer.\n";
            return 0;
        }

        if (!fs::is_directory(dataDir, ec))
        {
            std::cerr << "[Erreur] \"data\" existe mais n'est pas un dossier.\n";
            return 1;
        }

        std::size_t removedCount = 0;
        std::size_t errorCount = 0;
        bool keptDomain = false;

        for (const fs::directory_entry& entry : fs::directory_iterator(dataDir, ec))
        {
            const fs::path& entryPath = entry.path();
            const std::string filenameLower = toLowerAscii(entryPath.filename().string());

            // Conserve domaine.json (uniquement si c'est un fichier)
            if (filenameLower == "domaine.json" && entry.is_regular_file(ec))
            {
                keptDomain = true;
                continue;
            }

            std::error_code removeEc;
            const std::uintmax_t removed = fs::remove_all(entryPath, removeEc);

            if (removeEc)
            {
                std::cerr << "[Erreur] Impossible de supprimer \""
                          << entryPath.string() << "\" : "
                          << removeEc.message() << '\n';
                ++errorCount;
            }
            else
            {
                removedCount += static_cast<std::size_t>(removed);
            }
        }

        if (ec)
        {
            std::cerr << "[Erreur] Lecture du dossier \"data\" : "
                      << ec.message() << '\n';
            return 1;
        }

        std::cout << "[OK] Nettoyage de \"data\" termine ("
                  << removedCount << " element(s) supprime(s)).\n";

        if (keptDomain)
        {
            std::cout << "[OK] \"data/domaine.json\" a ete conserve.\n";
        }
        else
        {
            std::cout << "[Info] \"data/domaine.json\" n'etait pas present.\n";
        }

        return errorCount == 0 ? 0 : 1;
    }
}