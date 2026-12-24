# `src/cli/c_chapter.cpp` — Récupération et sélection des chapitres

## Responsabilité

Récupère les chapitres du scan sélectionné ou d’une URL, interprète les sélections individuelles et les plages `début^fin`, puis sauvegarde les données nécessaires au téléchargement.

## Interfaces et fonctionnement

Les fonctions publiques sont déclarées dans [`include/c_chapter.md`](../../include/c_chapter.md) lorsque l’en-tête correspondant existe. Les fonctions d’aide à l’analyse des arguments, de sérialisation et d’affichage restent internes au fichier.

## Relations avec le reste du projet

Ce module est compilé dans `mangacv2-cli` via `CMakeLists.txt` et appelé depuis `src/cli/main.cpp`. Les opérations métier réutilisent les modules de `src/core/`.

## Points à retenir

- Les chemins de données relatifs sont interprétés depuis le dossier de l’exécutable, après initialisation dans `main.cpp`.
- Les opérations longues peuvent recevoir le drapeau d’interruption déclenché par Ctrl+C.
- Les options réellement acceptées sont définies par `src/cli/main.cpp` et l’aide de `src/cli/c_help.cpp`.
