# `include/gfx.h` — API de rendu graphique

## Rôle

Déclare l’initialisation SDL_ttf, le cycle de frame, le dessin de formes/texte, les composants (boutons, cases, radio, progression), les outils de scroll et le rendu SVG.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Implémenté par `src/gfx.cpp`; utilisé par les trois modules d’écran. `config.h` fournit les couleurs; NanoSVG est intégré par les en-têtes dédiés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
