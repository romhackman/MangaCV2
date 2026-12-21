# `src/task.cpp` — Exécution en arrière-plan, logs et progression

## Responsabilité

Fournit `Task`, qui exécute une fonction de travail dans un thread, demande l’annulation et expose la fin/réussite. `Logger` conserve les lignes récentes et complètes; `Progress` expose phase, étape et élément via des atomiques.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/task.h`. `App` possède une tâche; les fonctions `domain`, `sitemap`, `scraper` et `pipeline` reçoivent le `TaskContext`. Les écrans de progression lisent logs et compteurs.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
