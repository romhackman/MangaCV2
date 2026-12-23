// ==========================================================
// platform.h  -  Couche cross-platform (Windows & Linux)
// ==========================================================
#pragma once

#include <filesystem>
#include <string>

namespace platform
{
    namespace fs = std::filesystem;

    // ---- UTF-8 <-> chemins ----
    std::wstring toWide(const std::string& s);
    std::string  toUtf8(const std::wstring& w);
    fs::path     pathFromUtf8(const std::string& s);
    std::string  pathToUtf8(const fs::path& p);

    // ---- demarrage ----
    fs::path exeDir();
    void     enterExeDir();            // Change le repertoire courant vers le dossier de l'exe

    // Sur Windows : rattache a la console parente si lance depuis un terminal.
    // Sur Linux : la sortie standard / terminal est deja disponible.
    void attachParentConsole();
    bool consoleActive();
    void consoleWrite(const std::string& line);

    // ---- dossiers / fichiers ----
    std::string defaultDestination();               // Documents/Manga (ou ~/Documents/Manga)
    std::string browseForFolder();                  // boite de dialogue, "" si annule/indisponible
    void        openFolder(const fs::path& p);      // Explorateur / gestionnaire de fichiers
    void        openInBrowser(const fs::path& file); // navigateur par defaut

    void showError(const std::string& title, const std::string& message);
}