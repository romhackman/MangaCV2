# `include/pipeline.h` — API de traitement complet

## Rôle

Déclare `DownloadOutcome` et `pipeline::runDownload()`, entrée unique de la chaîne téléchargement → PDF → copie.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Implémenté par `src/pipeline.cpp`; appelé par `App`. Dépend de `model.h` et `task.h` et coordonne downloader/pdf_builder/storage.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
