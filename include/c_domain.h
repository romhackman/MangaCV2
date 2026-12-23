#pragma once

#include <atomic>
#include <string>

namespace domaine_cli
{
    struct Options
    {
        bool resolve = false; // -r
        bool domain  = false; // -d
    };

    // Analyse les arguments de la ligne de commande (-r, -d)
    Options parseArgs(int argc, char* argv[]);

    // Affiche le contenu brut de data/domaine.json
    bool printDomainJson(const std::string& relativePath = "data/domaine.json");

    // Execute la resolution du domaine (-r) avec suivi des logs et support d'interruption (SIGINT)
    int runResolve(const std::atomic<bool>& interrupted);
}