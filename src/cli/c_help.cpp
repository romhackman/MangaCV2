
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
            : "programme";

        std::cout
            << "Usage : " << name << " [option]\n\n"
            << "Options :\n"
            << "  -r          Resout le domaine courant et met a jour la configuration.\n"
            << "  -d          Affiche le contenu de data/domaine.json.\n"
            << "  -sitemap    Construit la base sitemap et affiche les statistiques.\n"
            << "  -h, --help  Affiche cette aide et quitte.\n";
    }
}
