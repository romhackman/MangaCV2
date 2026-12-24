# `src/cli/c_update.cpp` — Vérification des mises à jour CLI

## Responsabilité

Interroge la dernière release GitHub, cherche un asset dont le nom suit `mangacv2-cli_win_v...`, compare la version trouvée à `cfg::CLI_VERSION` et affiche les instructions de téléchargement. Cette commande ne télécharge ni n’installe automatiquement la mise à jour.

## Interfaces et fonctionnement

Les fonctions publiques sont déclarées dans [`include/c_update.md`](../../include/c_update.md) lorsque l’en-tête correspondant existe. Les fonctions d’aide à l’analyse des arguments, de sérialisation et d’affichage restent internes au fichier.

## Relations avec le reste du projet

Ce module est compilé dans `mangacv2-cli` via `CMakeLists.txt` et appelé depuis `src/cli/main.cpp`. Les opérations métier réutilisent les modules de `src/core/`.

## Points à retenir

- Les chemins de données relatifs sont interprétés depuis le dossier de l’exécutable, après initialisation dans `main.cpp`.
- Les opérations longues peuvent recevoir le drapeau d’interruption déclenché par Ctrl+C.
- Les options réellement acceptées sont définies par `src/cli/main.cpp` et l’aide de `src/cli/c_help.cpp`.
