# `include/pdf_builder.h` — API de génération PDF

## Rôle

Expose la création d’un PDF depuis un dossier d’images et la conversion en lot des dossiers temporaires vers le répertoire de scan.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Implémenté par `src/pdf_builder.cpp`; appelé par `src/pipeline.cpp`. Utilise `TaskContext` pour progression et annulation.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
