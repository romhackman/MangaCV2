#include "c_download.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "model.h"
#include "pipeline.h"
#include "task.h"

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

        bool loadScrapeResultFromJson(
            const nlohmann::json& doc,
            ScrapeResult& outManga,
            std::vector<std::string>& outChapterNames,
            long long& outTargetPages
        )
        {
            outManga = ScrapeResult{};
            outChapterNames.clear();
            outTargetPages = 0;

            outManga.source = doc.value("source", "");
            outManga.identifier = doc.value("identifier", "");
            outManga.title = doc.value("title", outManga.identifier.empty() ? "Inconnu" : outManga.identifier);
            outManga.baseImageUrl = doc.value("base_image_url", "");

            std::set<std::size_t> explicitIndices;
            bool hasExplicitSelection = false;
            if (doc.contains("selected_chapters") && doc["selected_chapters"].is_array() && !doc["selected_chapters"].empty())
            {
                hasExplicitSelection = true;
                for (const auto& item : doc["selected_chapters"])
                {
                    if (item.is_number_integer() || item.is_number_unsigned())
                    {
                        const long long idxVal = item.get<long long>();
                        if (idxVal > 0)
                        {
                            explicitIndices.insert(static_cast<std::size_t>(idxVal));
                        }
                    }
                }
            }

            bool anyChapterSelectedFlag = false;
            if (doc.contains("chapters") && doc["chapters"].is_array())
            {
                std::size_t position = 0;
                for (const auto& chJson : doc["chapters"])
                {
                    ++position;
                    if (!chJson.is_object())
                        continue;

                    Chapter ch;
                    ch.name = chJson.value("name", "");
                    ch.images = chJson.value("images", 0LL);

                    if (hasExplicitSelection)
                    {
                        ch.selected = (explicitIndices.find(position) != explicitIndices.end());
                    }
                    else
                    {
                        ch.selected = chJson.value("selected", false);
                    }

                    if (ch.selected)
                    {
                        anyChapterSelectedFlag = true;
                    }

                    if (!ch.name.empty())
                    {
                        outManga.chapters.push_back(std::move(ch));
                    }
                }
            }

            // Si aucun chapitre n'est explicitement marque comme selectionne,
            // tous les chapitres disponibles sont consideres comme selectionnes.
            if (!anyChapterSelectedFlag && !hasExplicitSelection)
            {
                for (auto& ch : outManga.chapters)
                {
                    ch.selected = true;
                }
            }

            for (const auto& ch : outManga.chapters)
            {
                if (ch.selected)
                {
                    outChapterNames.push_back(ch.name);
                    outTargetPages += ch.images;
                }
            }

            return !outManga.chapters.empty();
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

        ScrapeResult manga;
        std::vector<std::string> chapterNames;
        long long computedTargetPages = 0;

        if (!loadScrapeResultFromJson(doc, manga, chapterNames, computedTargetPages))
        {
            std::cerr << "[Erreur] Aucun chapitre exploitable dans " << kChaptersCachePath << ".\n";
            return 1;
        }

        const std::size_t totalChapters = manga.chapters.size();
        const std::size_t targetChapters = chapterNames.size();
        const long long targetPages = (targetChapters < totalChapters)
            ? computedTargetPages
            : doc.value("total_images", computedTargetPages);

        const std::string chaptersLabel = (targetChapters < totalChapters)
            ? (std::to_string(targetChapters) + " / " + std::to_string(totalChapters) + " (selection)")
            : (std::to_string(totalChapters) + " (tous)");

        // 3. Recapitulatif avant confirmation
        std::cout << "\n=== Recapitulatif du telechargement ===\n"
                  << "  Nom         : " << manga.title << '\n'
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

        if (interrupted.load())
        {
            std::cout << "\n[Interrompu] Operation annulee.\n";
            return 1;
        }

        // 5. Execution du pipeline de telechargement
        Logger logger;
        Progress progress;
        TaskContext ctx{
            logger,
            progress,
            interrupted
        };

        DownloadOutcome outcome;
        std::string error;

        const bool ok = pipeline::runDownload(
            ctx,
            manga,
            chapterNames,
            destination,
            outcome,
            error
        );

        if (!ok)
        {
            std::cerr << "\n[Erreur] Echec du telechargement";
            if (!error.empty())
            {
                std::cerr << " : " << error;
            }
            std::cerr << ".\n";
            return 1;
        }

        std::cout << "\n=== Bilan du telechargement ===\n"
                  << "  PDF crees : " << outcome.pdfCount << '\n'
                  << "  Copies    : " << outcome.copied << '\n';

        if (!outcome.missing.empty())
        {
            std::cout << "  Manquants : ";
            for (std::size_t i = 0; i < outcome.missing.size(); ++i)
            {
                if (i > 0)
                    std::cout << ", ";
                std::cout << outcome.missing[i];
            }
            std::cout << '\n';
        }
        std::cout << "===============================\n";

        return 0;
    }
}