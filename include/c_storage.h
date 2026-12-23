#pragma once

namespace storage_cli
{
    // Supprime le contenu du dossier data/ sauf domaine.json
    // Retourne 0 en cas de succes, 1 en cas d'erreur.
    int clearDataExceptDomain();
}