# `include/nanosvgrast.h` — Rasterisation NanoSVG

## Rôle

Complément de NanoSVG chargé de convertir les chemins SVG analysés en une image raster. Il fournit la création/destruction du rasterizer et les structures internes nécessaires au rendu des formes, contours et remplissages.

## Relation avec le projet

Il est inclus par `src/gfx.cpp`, conjointement à `nanosvg.h`, pour dessiner les icônes vectorielles de l’interface dans le renderer SDL. `gfx.h` expose seulement la fonction de haut niveau `drawSvg()`/`drawSvgRotated()`; le reste de l’application n’a donc pas à manipuler directement les structures NanoSVG.

## Maintenance

En-tête tiers embarqué. Ne pas confondre avec un module applicatif; préserver la licence et la compatibilité avec la version de `nanosvg.h`.
