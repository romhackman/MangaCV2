# `src/cli/main.cpp` — Point d’entrée de la CLI

## Responsabilité

Traite les options générales, mémorise le dossier de lancement, se place dans le dossier de l’exécutable, installe la gestion de Ctrl+C et distribue les commandes vers les modules `c_*`. Les commandes reconnues incluent l’aide, la version, la résolution/lecture du domaine, le sitemap, la recherche, la sélection, les chapitres, le nettoyage, la mise à jour et le téléchargement.

## Interfaces et fonctionnement

Les fonctions publiques sont déclarées dans [`include/config.h`](../../include/config.md) lorsque l’en-tête correspondant existe. Les fonctions d’aide à l’analyse des arguments, de sérialisation et d’affichage restent internes au fichier.

## Relations avec le reste du projet

Ce module est compilé dans `mangacv2-cli` via `CMakeLists.txt` et appelé depuis `src/cli/main.cpp`. Les opérations métier réutilisent les modules de `src/core/`.

## Points à retenir

- Les chemins de données relatifs sont interprétés depuis le dossier de l’exécutable, après initialisation dans `main.cpp`.
- Les opérations longues peuvent recevoir le drapeau d’interruption déclenché par Ctrl+C.
- Les options réellement acceptées sont définies par `src/cli/main.cpp` et l’aide de `src/cli/c_help.cpp`.
