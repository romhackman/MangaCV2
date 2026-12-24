# `src/cli/c_storage.cpp` — Nettoyage des données locales

## Responsabilité

Implémente `-clear` : supprime le contenu de `data/` tout en préservant le fichier régulier `domaine.json`.

## Interfaces et fonctionnement

Les fonctions publiques sont déclarées dans [`include/c_storage.md`](../../include/c_storage.md) lorsque l’en-tête correspondant existe. Les fonctions d’aide à l’analyse des arguments, de sérialisation et d’affichage restent internes au fichier.

## Relations avec le reste du projet

Ce module est compilé dans `mangacv2-cli` via `CMakeLists.txt` et appelé depuis `src/cli/main.cpp`. Les opérations métier réutilisent les modules de `src/core/`.

## Points à retenir

- Les chemins de données relatifs sont interprétés depuis le dossier de l’exécutable, après initialisation dans `main.cpp`.
- Les opérations longues peuvent recevoir le drapeau d’interruption déclenché par Ctrl+C.
- Les options réellement acceptées sont définies par `src/cli/main.cpp` et l’aide de `src/cli/c_help.cpp`.
