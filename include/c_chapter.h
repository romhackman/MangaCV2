#pragma once

#include <atomic>
#include <string>

namespace chapter_cli
{
    // Lance la recherche des chapitres à partir du scan sélectionné (data/selected_manga.json)
    // selectionSpec : vide = tous, "1, 5, 9" = chapitres précis, "15^25" = plage de 15 à 25
    int run(std::atomic<bool>& interrupted, const std::string& selectionSpec = "");

    // Permet aussi de lancer la recherche des chapitres directement pour une URL de scan donnée
    int runForUrl(
        const std::string& scanUrl,
        std::atomic<bool>& interrupted,
        const std::string& selectionSpec = ""
    );
}