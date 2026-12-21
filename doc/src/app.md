# `src/app.cpp` — Orchestration de l’application

## Responsabilité

Porte l’objet `App` : écran courant, paramètres, bibliothèque, recherche, sélection des chapitres et résultats de tâches. Les méthodes `startSearchFlow`, `doSearch`, `startScrape` et `startDownload` lancent les opérations adaptées via `Task`; `update()` récupère les résultats une fois le thread terminé.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

`include/app.h` définit l’état et l’API publique. `screens.cpp` et les fichiers `screen_*.cpp` lisent cet état et appellent ses actions. Les modules `search`, `scraper`, `sitemap` et `pipeline` réalisent le travail métier. `storage` recharge ensuite la bibliothèque.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
