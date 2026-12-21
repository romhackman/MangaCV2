# `include/scraper.h` — API d’extraction des chapitres

## Rôle

Expose `scraper::fetch()` : à partir de l’URL d’un scan, remplit `ScrapeResult` ou retourne un message d’erreur.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Implémenté par `src/scraper.cpp`; appelé par `App` après sélection d’un résultat. Utilise `model.h` et `task.h`.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
