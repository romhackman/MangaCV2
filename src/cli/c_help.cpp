#include "c_help.h"

#include <iostream>
#include <string_view>

namespace cli
{
    bool isHelpFlag(const char* arg)
    {
        if (!arg)
            return false;

        const std::string_view sv(arg);
        return sv == "-h" || sv == "--help";
    }

    void printHelp(const char* progName)
    {
        const char* name = (progName && *progName)
            ? progName
            : "mangacv2-cli.exe";

        std::cout
            << "Usage : " << name << " [option]\n\n"
            << "Options :\n"
            << "  -r                        Resout le domaine courant et met a jour la configuration.\n"
            << "  -d                        Affiche le contenu de data/domaine.json.\n"
            << "  -sitemap                  Construit la base sitemap et affiche les statistiques.\n"
            << "\n"
            << "Recherche de mangas et chapitres :\n"
            << "  -f <nom>                  Recherche en ligne un manga par nom.\n"
            << "  -f -local <nom>           Recherche dans l'index local un manga par nom.\n"
            << "  -sl <chiffre>             Selectionne un resultat et recherche ses chapitres.\n"
            << "  -ch                       Affiche tous les chapitres et le total d'images.\n"
            << "  -ch \"1, 5, 9\"             Selectionne des chapitres precis et calcule leurs images.\n"
            << "  -ch 15^25                 Selectionne les chapitres de 15 a 25 et calcule leurs images.\n"
            << "  -ch \"1, 5, 15^25\"         Combine chapitres precis et plage de chapitres.\n"
            << "\n"
            << "Telechargement :\n"
            << "  -dc                       Prepare le telechargement (destination : dossier courant).\n"
            << "  -dc -o <chemin>           Prepare le telechargement vers un dossier de destination.\n"
            << "\n"
            << "Aide :\n"
            << "  -v, --version             Affiche la version du CLI et quitte.\n"
            << "  -clear                    Supprime le contenu de data/ sauf domaine.json.\n"
            << "  -h, --help                Affiche cette aide et quitte.\n"
            << "  update                    Verifie si une mise a jour du CLI est disponible.\n";
    }
}