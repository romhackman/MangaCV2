# `include/config.h` — Constantes globales

## Rôle

Définit dimensions de fenêtre, nom/version, chemins des fichiers/dossiers de travail, URL portail/domaine par défaut et palette de couleurs SDL.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Inclus par les modules qui ont besoin de constantes communes : `main`, `app`, `settings`, `storage`, `domain`, `sitemap`, `pipeline`, `gfx` et écrans.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
