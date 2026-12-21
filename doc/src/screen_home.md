# `src/screen_home.cpp` — Écran d’accueil et paramètres

## Responsabilité

Dessine et traite les interactions de l’accueil (dossiers, PDF, accès à la recherche) et de la page paramètres (destination, ouverture après traitement, mise à jour de la base et cache).

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/screens.h`. Travaille sur `App`, utilise `layout` pour les rectangles, `gfx` pour le rendu, `platform` pour choisir/ouvrir des dossiers et `utils` pour l’affichage.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
