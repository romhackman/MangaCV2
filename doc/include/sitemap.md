# `include/sitemap.h` — API de création de l’index

## Rôle

Expose `sitemap::buildIndex()` pour générer la base locale à partir du sitemap du domaine courant.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Implémenté par `src/sitemap.cpp`; le JSON est lu ensuite par `search.cpp`. Exécution annulable via `TaskContext`.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
