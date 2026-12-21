# `include/nanosvg.h` — Analyseur SVG NanoSVG

## Rôle

En-tête tiers intégré au projet pour analyser un document SVG et le convertir en une structure de formes, chemins, couleurs, gradients et dimensions. Il expose notamment le chargement depuis un fichier ou une chaîne et la libération de l’image analysée.

## Relation avec le projet

`src/gfx.cpp` utilise NanoSVG pour charger les icônes SVG de `resources/ui/`. Le rasterizer défini dans `nanosvgrast.h` transforme ensuite les formes en pixels utilisables par SDL.

## Maintenance

Ce fichier est une dépendance embarquée, pas une API métier MangaCV2. Éviter les modifications locales sauf nécessité précise; conserver sa licence et ses mentions d’origine lors de toute redistribution.
