# `include/storage.h` — API du stockage et de la bibliothèque

## Rôle

Déclare les entrées de dossiers/PDF et les fonctions de taille/cache, journal, listing, détection d’un PDF et copie récursive.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Implémenté par `src/storage.cpp`; utilisé par `App` et `pipeline`. Les chemins applicatifs viennent de `config.h`.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
