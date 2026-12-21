# `include/task.h` — API des tâches

## Rôle

Déclare `Logger`, `Progress`, `Phase`, `TaskContext` et `Task`. Le contexte transmis aux workers expose le journal, la progression et le drapeau d’annulation.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Implémenté par `src/task.cpp`; `App` possède `Task` et transmet son contexte aux fonctions longues. Les écrans consultent les données publiées.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
