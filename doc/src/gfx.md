# `src/gfx.cpp` — Rendu graphique SDL2

## Responsabilité

Implémente les primitives de rendu, le texte SDL_ttf, les composants d’interface, les barres de progression, le clipping, les scrollbars et le rendu des icônes SVG via NanoSVG.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/gfx.h`. Appelé par les écrans. Dépend de `config.h`, `platform.h`, `utils.h`, `nanosvg.h` et `nanosvgrast.h`.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
