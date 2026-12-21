# `src/pipeline.cpp` — Pipeline complet de téléchargement

## Responsabilité

Enchaîne les étapes métier : téléchargement des images, conversion en PDF, puis copie des PDF vers la destination de l’utilisateur. Agrège le résultat dans `DownloadOutcome` et transmet les erreurs/annulations.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/pipeline.h`. Appelé par `App::startDownload()` dans `app.cpp`. Coordonne `downloader`, `pdf_builder` et `storage`; le contexte `TaskContext` est fourni par `Task`.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
