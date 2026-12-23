#include "c_chapter.h"

#include <cctype>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>

#include <nlohmann/json.hpp>

#include "model.h"
#include "scraper.h"
#include "task.h"

namespace fs = std::filesystem;

namespace chapter_cli
{
    namespace
    {
        constexpr const char* kSelectedMangaPath = "data/selected_manga.json";
        constexpr const char* kChaptersCachePath = "data/last_chapters.json";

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

        bool parsePositiveNumber(const std::string& str, std::size_t& outValue)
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

                outValue = static_cast<std::size_t>(val);
                return true;
            }
            catch (...)
            {
                return false;
            }
        }

        // Supporte :
        // - chapitres separes par ',' ou espace : "1, 5, 9" ou "1 5 9"
        // - plage avec '^' : "15^25"
        // - combinaison : "1, 5, 15^25"
        bool parseSelection(
            const std::string& spec,
            std::size_t totalChapters,
            std::set<std::size_t>& outSelected,
            std::string& outError
        )
        {
            outSelected.clear();
            outError.clear();

            const std::string cleaned = trim(spec);
            if (cleaned.empty())
                return true;

            // Uniformise les separateurs d'elements (espaces -> virgules)
            std::string normalized;
            normalized.reserve(cleaned.size());
            for (char ch : cleaned)
            {
                if (std::isspace(static_cast<unsigned char>(ch)))
                {
                    if (!normalized.empty() && normalized.back() != ',')
                        normalized += ',';
                }
                else
                {
                    normalized += ch;
                }
            }

            std::stringstream ss(normalized);
            std::string token;

            while (std::getline(ss, token, ','))
            {
                const std::string part = trim(token);
                if (part.empty())
                    continue;

                const std::size_t rangePos = part.find('^');
                if (rangePos != std::string::npos)
                {
                    const std::string startStr = trim(part.substr(0, rangePos));
                    const std::string endStr = trim(part.substr(rangePos + 1));

                    std::size_t startIdx = 0;
                    std::size_t endIdx = 0;

                    if (!parsePositiveNumber(startStr, startIdx) || !parsePositiveNumber(endStr, endIdx))
                    {
                        outError = "Plage invalide : \"" + part + "\" (exemple attendu : 15^25).";
                        return false;
                    }

                    if (startIdx > endIdx)
                    {
                        outError = "Plage invalide (" + std::to_string(startIdx) + "^" + std::to_string(endIdx) + ").";
                        return false;
                    }

                    if (endIdx > totalChapters)
                    {
                        outError = "Chapitre " + std::to_string(endIdx)
                                   + " hors limites (max : " + std::to_string(totalChapters) + ").";
                        return false;
                    }

                    for (std::size_t i = startIdx; i <= endIdx; ++i)
                    {
                        outSelected.insert(i);
                    }
                }
                else
                {
                    std::size_t singleIdx = 0;
                    if (!parsePositiveNumber(part, singleIdx))
                    {
                        outError = "Numero de chapitre invalide : \"" + part + "\".";
                        return false;
                    }

                    if (singleIdx > totalChapters)
                    {
                        outError = "Chapitre " + std::to_string(singleIdx)
                                   + " hors limites (max : " + std::to_string(totalChapters) + ").";
                        return false;
                    }

                    outSelected.insert(singleIdx);
                }
            }

            if (outSelected.empty())
            {
                outError = "Aucun chapitre valide dans \"" + spec + "\".";
                return false;
            }

            return true;
        }

        bool loadSelectedScanUrl(std::string& outUrl, std::string& outIdentifier)
        {
            outUrl.clear();
            outIdentifier.clear();

            std::ifstream in(kSelectedMangaPath);
            if (!in.is_open())
            {
                std::cerr << "[Erreur] Aucun scan selectionne (" << kSelectedMangaPath
                          << "). Lancez d'abord -f puis -sl <chiffre>.\n";
                return false;
            }

            nlohmann::json doc;
            try
            {
                in >> doc;
            }
            catch (...)
            {
                std::cerr << "[Erreur] Fichier corrompu : " << kSelectedMangaPath << ".\n";
                return false;
            }

            if (!doc.is_object())
            {
                std::cerr << "[Erreur] Format invalide dans " << kSelectedMangaPath << ".\n";
                return false;
            }

            outIdentifier = doc.value("identifier", "");
            outUrl = doc.value("url", "");

            if (outUrl.empty())
            {
                std::cerr << "[Erreur] URL manquante dans " << kSelectedMangaPath << ".\n";
                return false;
            }

            return true;
        }

        bool saveChaptersToJson(
            const ScrapeResult& result,
            const std::set<std::size_t>& selectedIndices,
            long long selectedImages
        )
        {
            try
            {
                const fs::path outPath(kChaptersCachePath);
                if (!outPath.parent_path().empty())
                {
                    fs::create_directories(outPath.parent_path());
                }

                const bool hasExplicitSelection = !selectedIndices.empty();
                nlohmann::json chaptersJson = nlohmann::json::array();
                long long totalImages = 0;

                for (std::size_t i = 0; i < result.chapters.size(); ++i)
                {
                    const auto& ch = result.chapters[i];
                    const std::size_t oneBasedIndex = i + 1;
                    const bool isSelected = hasExplicitSelection
                        ? (selectedIndices.find(oneBasedIndex) != selectedIndices.end())
                        : ch.selected;

                    totalImages += ch.images;
                    chaptersJson.push_back({
                        {"index", oneBasedIndex},
                        {"name", ch.name},
                        {"images", ch.images},
                        {"selected", isSelected}
                    });
                }

                nlohmann::json doc = {
                    {"source", result.source},
                    {"identifier", result.identifier},
                    {"title", result.title},
                    {"base_image_url", result.baseImageUrl},
                    {"chapter_count", result.chapters.size()},
                    {"total_images", totalImages},
                    {"chapters", chaptersJson}
                };

                if (hasExplicitSelection)
                {
                    nlohmann::json selectedJson = nlohmann::json::array();
                    for (std::size_t idx : selectedIndices)
                    {
                        selectedJson.push_back(idx);
                    }
                    doc["selected_chapters"] = selectedJson;
                    doc["selected_chapter_count"] = selectedIndices.size();
                    doc["selected_total_images"] = selectedImages;
                }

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
    }

    int runForUrl(
        const std::string& scanUrl,
        std::atomic<bool>& interrupted,
        const std::string& selectionSpec
    )
    {
        if (scanUrl.empty())
        {
            std::cerr << "[Erreur] URL du scan vide.\n";
            return 1;
        }

        Logger logger;
        Progress progress;

        TaskContext ctx{
            logger,
            progress,
            interrupted
        };

        ScrapeResult result;
        std::string error;

        if (!scraper::fetch(ctx, scanUrl, result, error))
        {
            std::cerr << "[Erreur] " << error << '\n';
            return 1;
        }

        const std::size_t totalChapters = result.chapters.size();
        long long totalAllImages = 0;
        for (const auto& ch : result.chapters)
        {
            totalAllImages += ch.images;
        }

        std::set<std::size_t> selectedIndices;
        long long selectedImages = totalAllImages;

        if (!trim(selectionSpec).empty())
        {
            std::string parseError;
            if (!parseSelection(selectionSpec, totalChapters, selectedIndices, parseError))
            {
                std::cerr << "[Erreur] " << parseError << '\n';
                return 1;
            }

            for (std::size_t i = 0; i < result.chapters.size(); ++i)
            {
                result.chapters[i].selected = (selectedIndices.find(i + 1) != selectedIndices.end());
            }

            selectedImages = 0;
            std::cout << "\n--- Chapitres selectionnes (" << selectedIndices.size() << ") ---\n";
            for (std::size_t idx : selectedIndices)
            {
                const auto& ch = result.chapters[idx - 1];
                selectedImages += ch.images;
                std::cout << "  #" << idx << " | " << ch.name
                          << " -> " << ch.images << " images\n";
            }
            std::cout << "----------------------------------------\n"
                      << "Chapitres : " << selectedIndices.size() << " / " << totalChapters << '\n'
                      << "Images    : " << selectedImages << " / " << totalAllImages << '\n'
                      << "\nTelechargement :\n"
                      << "  mangacv2-cli.exe -dc                       Prepare le telechargement (destination : dossier courant).\n"
                      << "  mangacv2-cli.exe -dc -o <chemin>           Prepare le telechargement vers un dossier de destination.\n"
                      << "  Exemple : mangacv2-cli.exe -dc -o C:\\Users\\romhackman\n";
        }
        else
        {
            std::cout << "\n--- Resume complet ---\n"
                      << "Chapitres : " << totalChapters << '\n'
                      << "Images    : " << totalAllImages << '\n'
                      << "\nPour selectionner des chapitres et calculer leurs images :\n"
                      << "  mangacv2-cli.exe -ch \"1, 5, 9\"        (chapitres precis)\n"
                      << "  mangacv2-cli.exe -ch 15^25            (plage de chapitres)\n"
                      << "  mangacv2-cli.exe -ch \"1, 5, 15^25\"    (combinaison)\n";
        }

        if (!saveChaptersToJson(result, selectedIndices, selectedImages))
        {
            std::cerr << "[Avertissement] Sauvegarde impossible dans "
                      << kChaptersCachePath << ".\n";
        }

        return 0;
    }

    int run(std::atomic<bool>& interrupted, const std::string& selectionSpec)
    {
        std::string url;
        std::string identifier;

        if (!loadSelectedScanUrl(url, identifier))
        {
            return 1;
        }

        return runForUrl(url, interrupted, selectionSpec);
    }
}