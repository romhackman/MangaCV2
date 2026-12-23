# `src/cli/c_help.cpp` — Aide et détection des drapeaux d’aide CLI

## Responsabilité

Détecte les options d’aide (`-h`, `--help`) et affiche le manuel d’utilisation complet de `mangacv2-cli` sur la sortie standard, regroupant les options générales, la recherche, la sélection de chapitres et le téléchargement.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions `isHelpFlag()` et `printHelp()` déclarées dans `c_help.h` au sein de l’espace de noms `cli`. Si aucun nom de programme n’est fourni, `mangacv2-cli.exe` est utilisé par défaut.

## Relations avec le reste du projet

Déclaré dans `include/c_help.h` et appelé par `main.cpp` lors du traitement prioritaire de `-h`/`--help` ou en cas d’absence d’option valide. Aucune dépendance vers les modules métier, réseau ou disque.

## Points à retenir

- Ce fichier fait partie de l’exécutable en ligne de commande `mangacv2-cli`.
- Toute nouvelle option ajoutée dans `main.cpp` doit être documentée dans `printHelp()`.
- Ne dépend d’aucun fichier de configuration ou état persistant.