#include "c_download.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <thread>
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
        constexpr int kProgressBarWidth = 28;
        constexpr auto kProgressPollInterval = std::chrono::milliseconds(100);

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

        const char* phaseLabel(Phase p)
        {
            switch (p)
            {
                case Phase::Download: return "Telechargement";
                case Phase::Pdf:      return "Creation PDF";
                case Phase::Copy:     return "Copie";
                case Phase::Idle:
                default:              return "Preparation";
            }
        }

        double computeOverallRatio(const Progress& progress)
        {
            const Phase p = progress.current();
            const int stage = std::max(0, progress.stage.load());
            const int stageTotal = std::max(0, progress.stageTotal.load());
            const int item = std::max(0, progress.item.load());
            const int itemTotal = std::max(0, progress.itemTotal.load());

            double phaseFraction = 0.0;
            if (stageTotal > 0)
            {
                double s = static_cast<double>(std::min(stage, stageTotal)) / static_cast<double>(stageTotal);
                if (itemTotal > 0 && stage < stageTotal)
                {
                    const double sub = static_cast<double>(std::min(item, itemTotal)) / static_cast<double>(itemTotal);
                    s = (static_cast<double>(stage) + sub) / static_cast<double>(stageTotal);
                }
                phaseFraction = std::clamp(s, 0.0, 1.0);
            }
            else if (itemTotal > 0)
            {
                phaseFraction = std::clamp(
                    static_cast<double>(std::min(item, itemTotal)) / static_cast<double>(itemTotal),
                    0.0,
                    1.0
                );
            }

            // Poids indicatifs des 3 phases : Download (65%), Pdf (25%), Copy (10%)
            switch (p)
            {
                case Phase::Idle:
                    return 0.0;
                case Phase::Download:
                    return 0.65 * phaseFraction;
                case Phase::Pdf:
                    return 0.65 + 0.25 * (stageTotal > 0 || itemTotal > 0 ? phaseFraction : 0.5);
                case Phase::Copy:
                    return 0.90 + 0.10 * (stageTotal > 0 || itemTotal > 0 ? phaseFraction : 0.5);
                default:
                    return 0.0;
            }
        }

        std::string formatProgressLine(const Progress& progress, std::size_t& lastRenderedLen)
        {
            const double ratio = std::clamp(computeOverallRatio(progress), 0.0, 1.0);
            const int percent = static_cast<int>(std::llround(ratio * 100.0));
            const int filled = static_cast<int>(std::llround(ratio * static_cast<double>(kProgressBarWidth)));

            std::string bar;
            bar.reserve(static_cast<std::size_t>(kProgressBarWidth));
            for (int i = 0; i < kProgressBarWidth; ++i)
            {
                if (i < filled)
                    bar.push_back('#');
                else if (i == filled && filled < kProgressBarWidth)
                    bar.push_back('>');
                else
                    bar.push_back('-');
            }

            const Phase p = progress.current();
            const int stage = progress.stage.load();
            const int stageTotal = progress.stageTotal.load();
            const int item = progress.item.load();
            const int itemTotal = progress.itemTotal.load();

            std::string detail = phaseLabel(p);
            if (stageTotal > 0)
            {
                detail += " [" + std::to_string(stage) + "/" + std::to_string(stageTotal) + "]";
            }
            if (itemTotal > 0)
            {
                detail += " (" + std::to_string(item) + "/" + std::to_string(itemTotal) + ")";
            }

            std::string line = "\r[" + bar + "] " +
                               (percent < 10 ? "  " : (percent < 100 ? " " : "")) +
                               std::to_string(percent) + "% - " + detail;

            const std::size_t contentLen = line.size() - 1; // exclut '\r'
            if (contentLen < lastRenderedLen)
            {
                line.append(lastRenderedLen - contentLen, ' ');
            }
            lastRenderedLen = contentLen;
            return line;
        }

        class ConsoleProgressBar
        {
        public:
            explicit ConsoleProgressBar(const Progress& progress)
                : progress_(progress), stop_(false), lastLen_(0)
            {
                worker_ = std::thread([this]() { runLoop(); });
            }

            ~ConsoleProgressBar()
            {
                stop();
            }

            ConsoleProgressBar(const ConsoleProgressBar&) = delete;
            ConsoleProgressBar& operator=(const ConsoleProgressBar&) = delete;

            void stop()
            {
                bool expected = false;
                if (!stop_.compare_exchange_strong(expected, true))
                    return;

                if (worker_.joinable())
                    worker_.join();

                // Efface proprement la ligne de barre avant d'afficher la suite
                if (lastLen_ > 0)
                {
                    std::cout << '\r' << std::string(lastLen_, ' ') << '\r' << std::flush;
                }
            }

        private:
            void runLoop()
            {
                while (!stop_.load())
                {
                    std::cout << formatProgressLine(progress_, lastLen_) << std::flush;
                    std::this_thread::sleep_for(kProgressPollInterval);
                }
            }

            const Progress& progress_;
            std::atomic<bool> stop_;
            std::size_t lastLen_;
            std::thread worker_;
        };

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

        // 5. Execution du pipeline de telechargement avec barre de progression
        Logger logger;
        Progress progress;
        TaskContext ctx{
            logger,
            progress,
            interrupted
        };

        DownloadOutcome outcome;
        std::string error;

        bool ok = false;
        {
            ConsoleProgressBar progressBar(progress);
            ok = pipeline::runDownload(
                ctx,
                manga,
                chapterNames,
                destination,
                outcome,
                error
            );
        }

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