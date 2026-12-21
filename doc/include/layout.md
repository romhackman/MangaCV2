# `include/layout.h` — Géométrie de l’interface

## Rôle

Centralise les rectangles SDL des zones interactives et les hauteurs de ligne pour accueil, paramètres, recherche, chapitres et progression.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Inclus par `screens.cpp` et les fichiers `screen_*.cpp`. Les coordonnées sont exprimées dans le repère de la fenêtre défini dans `config.h`.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
