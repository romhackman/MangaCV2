// ==========================================================
// config.h  -  Constantes globales : fichiers
// ==========================================================
#pragma once

namespace cfg
{
    constexpr int WINDOW_W = 1000;
    constexpr int WINDOW_H = 700;

    constexpr const char* APP_NAME    = "MangaCV2";
    constexpr const char* APP_VERSION = "v0.2.4";
    constexpr const char* CORE_VERSION = "v0.2.5";
    constexpr const char* CLI_VERSION = "v0.1.1";
    constexpr const char* APP_CREATOR = "by romhackman";

    // Tous les chemins sont relatifs au dossier de l'exe
    // (le programme s'y place au demarrage).
    constexpr const char* FONT_PATH     = "data/font/yoruka.ttf";
    constexpr const char* SETTINGS_FILE = "settings.json";
    constexpr const char* DOMAIN_FILE   = "data/domaine.json";
    constexpr const char* HERITAGE_FILE = "data/heritage.json";
    constexpr const char* LOG_FILE      = "last_run.log";

    constexpr const char* TEMP_DIR      = "temp";
    constexpr const char* SCAN_DIR      = "scan";
    constexpr const char* DATA_TEMP_DIR = "data/temp";

    // Page d'entree qui redirige vers le domaine courant du site
    constexpr const char* PORTAL_URL    = "https://anime-sama.pw";
    // Domaine utilise tant que data/domaine.json n'existe pas
    constexpr const char* DEFAULT_BASE  = "https://anime-sama.to";
}

