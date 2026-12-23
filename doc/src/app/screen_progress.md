# `src/app/screen_progress.cpp` — Écrans de progression et de résultat

## Responsabilité

Affiche les états de préparation, scraping, téléchargement, fin et erreur. Lit les informations de `Task::progress()` et `Task::log()` et propose les actions de retour ou d’annulation adaptées.

## Interfaces et fonctionnement

L’implémentation est la référence pour le comportement effectif. Les déclarations partagées, lorsqu’elles existent, sont exposées dans [`include/screens.h`](../../include/screens.md). Les fonctions internes et détails d’algorithme restent privés au fichier.

## Relations avec le reste du projet

Ce module appartient à la cible `MangaCV2` définie dans `CMakeLists.txt`. Il échange les données métier via les structures de `model.h` et, pour les opérations longues, via `TaskContext` lorsque cela s’applique.

## Points à retenir

- Le fichier source est actif dans l’archive actuelle.
- Les chemins, constantes et versions communes sont définis dans `include/config.h` lorsqu’ils sont centralisés.
- Pour modifier le contrat entre modules, mettre à jour l’en-tête correspondant et sa fiche dans `doc/include/`.
