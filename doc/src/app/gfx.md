# `src/app/gfx.cpp` — Rendu graphique SDL2

## Responsabilité

Centralise les primitives de dessin : texte, rectangles, boutons, cases, boutons radio, progression, journaux, barres de défilement et rendu SVG. Les écrans utilisent cette couche au lieu de dessiner directement leurs contrôles.

## Interfaces et fonctionnement

L’implémentation est la référence pour le comportement effectif. Les déclarations partagées, lorsqu’elles existent, sont exposées dans [`include/gfx.h`](../../include/gfx.md). Les fonctions internes et détails d’algorithme restent privés au fichier.

## Relations avec le reste du projet

Ce module appartient à la cible `MangaCV2` définie dans `CMakeLists.txt`. Il échange les données métier via les structures de `model.h` et, pour les opérations longues, via `TaskContext` lorsque cela s’applique.

## Points à retenir

- Le fichier source est actif dans l’archive actuelle.
- Les chemins, constantes et versions communes sont définis dans `include/config.h` lorsqu’ils sont centralisés.
- Pour modifier le contrat entre modules, mettre à jour l’en-tête correspondant et sa fiche dans `doc/include/`.
