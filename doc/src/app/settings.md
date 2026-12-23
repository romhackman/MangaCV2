# `src/app/settings.cpp` — Chargement et sauvegarde des paramètres

## Responsabilité

Lit et écrit `settings.json`. Les paramètres actuellement exposés sont le dossier de destination et l’ouverture automatique après traitement.

## Interfaces et fonctionnement

L’implémentation est la référence pour le comportement effectif. Les déclarations partagées, lorsqu’elles existent, sont exposées dans [`include/settings.h`](../../include/settings.md). Les fonctions internes et détails d’algorithme restent privés au fichier.

## Relations avec le reste du projet

Ce module appartient à la cible `MangaCV2` définie dans `CMakeLists.txt`. Il échange les données métier via les structures de `model.h` et, pour les opérations longues, via `TaskContext` lorsque cela s’applique.

## Points à retenir

- Le fichier source est actif dans l’archive actuelle.
- Les chemins, constantes et versions communes sont définis dans `include/config.h` lorsqu’ils sont centralisés.
- Pour modifier le contrat entre modules, mettre à jour l’en-tête correspondant et sa fiche dans `doc/include/`.
