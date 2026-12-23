# `src/app/screen_search.cpp` — Préparation, recherche et chapitres

## Responsabilité

Gère les vues de préparation de l’index, recherche directe ou locale, résultats, choix des scans, récupération des chapitres et sélection avant téléchargement.

## Interfaces et fonctionnement

L’implémentation est la référence pour le comportement effectif. Les déclarations partagées, lorsqu’elles existent, sont exposées dans [`include/screens.h`](../../include/screens.md). Les fonctions internes et détails d’algorithme restent privés au fichier.

## Relations avec le reste du projet

Ce module appartient à la cible `MangaCV2` définie dans `CMakeLists.txt`. Il échange les données métier via les structures de `model.h` et, pour les opérations longues, via `TaskContext` lorsque cela s’applique.

## Points à retenir

- Le fichier source est actif dans l’archive actuelle.
- Les chemins, constantes et versions communes sont définis dans `include/config.h` lorsqu’ils sont centralisés.
- Pour modifier le contrat entre modules, mettre à jour l’en-tête correspondant et sa fiche dans `doc/include/`.
