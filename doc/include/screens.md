# `include/screens.h` — API des écrans

## Rôle

Déclare le routeur de rendu/clic, l’en-tête commun et les fonctions de chaque écran (accueil, paramètres, recherche, chapitres, progression, fin et erreur).

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Implémenté dans `src/screens.cpp`, `src/screen_home.cpp`, `src/screen_search.cpp` et `src/screen_progress.cpp`. Prend `App` en référence.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
