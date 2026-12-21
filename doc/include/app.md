# `include/app.h` — État applicatif et navigation

## Rôle

Déclare `Screen` et `App`, l’objet central qui contient les paramètres, la tâche active, les résultats, la bibliothèque, l’état de recherche et les chapitres sélectionnés. Les méthodes publiques organisent la navigation et déclenchent les opérations asynchrones.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Inclut `model.h`, `pipeline.h`, `settings.h`, `storage.h` et `task.h`. Implémenté par `src/app.cpp`; consommé par `main.cpp` et les écrans.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
