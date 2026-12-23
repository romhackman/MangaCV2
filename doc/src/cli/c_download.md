# `src/cli/c_download.cpp` — Téléchargement, PDF et copie

## Responsabilité

Charge les chapitres préparés, détermine la destination, demande confirmation et exécute `pipeline::runDownload()` avec affichage de progression et bilan.

## Interfaces et fonctionnement

Les fonctions publiques sont déclarées dans [`include/c_download.md`](../../include/c_download.md) lorsque l’en-tête correspondant existe. Les fonctions d’aide à l’analyse des arguments, de sérialisation et d’affichage restent internes au fichier.

## Relations avec le reste du projet

Ce module est compilé dans `mangacv2-cli` via `CMakeLists.txt` et appelé depuis `src/cli/main.cpp`. Les opérations métier réutilisent les modules de `src/core/`.

## Points à retenir

- Les chemins de données relatifs sont interprétés depuis le dossier de l’exécutable, après initialisation dans `main.cpp`.
- Les opérations longues peuvent recevoir le drapeau d’interruption déclenché par Ctrl+C.
- Les options réellement acceptées sont définies par `src/cli/main.cpp` et l’aide de `src/cli/c_help.cpp`.
