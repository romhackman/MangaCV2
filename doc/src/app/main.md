# `src/app/main.cpp` — Point d’entrée de l’application graphique

## Responsabilité

Initialise SDL2/SDL_ttf, crée la fenêtre et le renderer, initialise `gfx`, puis exécute la boucle événements/rendu. La fermeture déclenche l’arrêt des tâches et la libération des ressources.

## Interfaces et fonctionnement

L’implémentation est la référence pour le comportement effectif. Les déclarations partagées, lorsqu’elles existent, sont exposées dans [`include/app.h`](../../include/app.md). Les fonctions internes et détails d’algorithme restent privés au fichier.

## Relations avec le reste du projet

Ce module appartient à la cible `MangaCV2` définie dans `CMakeLists.txt`. Il échange les données métier via les structures de `model.h` et, pour les opérations longues, via `TaskContext` lorsque cela s’applique.

## Points à retenir

- Le fichier source est actif dans l’archive actuelle.
- Les chemins, constantes et versions communes sont définis dans `include/config.h` lorsqu’ils sont centralisés.
- Pour modifier le contrat entre modules, mettre à jour l’en-tête correspondant et sa fiche dans `doc/include/`.
