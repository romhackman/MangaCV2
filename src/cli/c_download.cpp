#include "c_download.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace fs = std::filesystem;

namespace download_cli
{
    namespace
    {
        constexpr const char* kChaptersCachePath = "data/last_chapters.json";

        std::string toLower(std::string s)
        {
            std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            });
            return s;
        }

        std::string trim(const std::string& str)
        {
            std::size_t start = 0;
            while (start < str.size() && std::isspace(static_cast<unsigned char>(str[start])))
                ++start;

            std::size_t end = str.size();
            while (end > start && std::isspace(static_cast<unsigned char>(str[end - 1])))
                --end;

            return str.substr(start, end - start);
        }

        bool askConfirmation()
        {
            std::string answer;
            while (true)
            {
                std::cout << "Confirmer le telechargement ? [y/n] : ";
                if (!std::getline(std::cin, answer))
                    return false;

                const std::string cleaned = toLower(trim(answer));
                if (cleaned == "y" || cleaned == "yes" || cleaned == "o" || cleaned == "oui")
                    return true;
                if (cleaned == "n" || cleaned == "no" || cleaned == "non")
                    return false;

                std::cout << "Reponse invalide. Veuillez taper 'y' ou 'n'.\n";
            }
        }
    }

    int run(
        int argc,
        char* argv[],
        int flagIndex,
        const fs::path& launchDir,
        std::atomic<bool>& interrupted
    )
    {
        (void)interrupted;

        // 1. Lecture optionnelle de -o <chemin>
        fs::path destination = launchDir;
        bool hasCustomOutput = false;

        for (int i = flagIndex + 1; i < argc; ++i)
        {
            if (std::string(argv[i]) == "-o")
            {
                if (i + 1 >= argc || std::string(argv[i + 1]).empty())
                {
                    std::cerr << "[Erreur] Chemin manquant apres l'option -o.\n";
                    return 1;
                }
                destination = fs::path(argv[i + 1]);
                if (destination.is_relative())
                {
                    destination = launchDir / destination;
                }
                hasCustomOutput = true;
                break;
            }
        }

        // Normalise le chemin affiche
        try
        {
            destination = fs::weakly_canonical(destination);
        }
        catch (...)
        {
            destination = destination.lexically_normal();
        }

        // 2. Chargement des chapitres depuis data/last_chapters.json
        std::ifstream in(kChaptersCachePath);
        if (!in.is_open())
        {
            std::cerr << "[Erreur] Aucun chapitre trouve (" << kChaptersCachePath
                      << "). Lancez d'abord -f, -sl <chiffre> puis -ch.\n";
            return 1;
        }

        nlohmann::json doc;
        try
        {
            in >> doc;
        }
        catch (...)
        {
            std::cerr << "[Erreur] Fichier corrompu : " << kChaptersCachePath << ".\n";
            return 1;
        }

        if (!doc.is_object())
        {
            std::cerr << "[Erreur] Format invalide dans " << kChaptersCachePath << ".\n";
            return 1;
        }

        const std::string title = doc.value("title", doc.value("identifier", "Inconnu"));
        const std::size_t totalChapters = doc.value("chapter_count", std::size_t{0});
        const long long totalPages = doc.value("total_images", 0LL);

        std::size_t targetChapters = totalChapters;
        long long targetPages = totalPages;
        std::string chaptersLabel = std::to_string(totalChapters) + " (tous)";

        if (doc.contains("selected_chapters") && doc["selected_chapters"].is_array() && !doc["selected_chapters"].empty())
        {
            targetChapters = doc.value("selected_chapter_count", doc["selected_chapters"].size());
            targetPages = doc.value("selected_total_images", totalPages);
            chaptersLabel = std::to_string(targetChapters) + " / " + std::to_string(totalChapters) + " (selection)";
        }

        // 3. Recapitulatif avant confirmation
        std::cout << "\n=== Recapitulatif du telechargement ===\n"
                  << "  Nom         : " << title << '\n'
                  << "  Chapitres   : " << chaptersLabel << '\n'
                  << "  Pages       : " << targetPages << '\n'
                  << "  Destination : " << destination.string()
                  << (hasCustomOutput ? " (option -o)" : " (dossier courant)") << '\n'
                  << "=======================================\n\n";

        // 4. Confirmation [y/n]
        if (!askConfirmation())
        {
            std::cout << "[Annule] Telechargement annule par l'utilisateur.\n";
            return 0;
        }

        // 5. Simulation (telechargement pas encore implemente)
        std::cout << "\n[Info] Telechargement confirme pour \"" << title << "\" "
                  << "(" << targetChapters << " chapitre(s), " << targetPages << " page(s)) "
                  << "vers \"" << destination.string() << "\".\n"
                  << "[Info] Le moteur de telechargement n'est pas encore implemente.\n";

        return 0;
    }
}