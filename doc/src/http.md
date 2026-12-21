# `src/http.cpp` — Couche HTTP libcurl

## Responsabilité

Centralise les requêtes GET/POST et le téléchargement vers fichier. `Session` conserve un handle curl afin de réutiliser les connexions; les délais, en-têtes, User-Agent et annulation sont configurables dans `Request`/`get()`.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/http.h`. Utilisé par `domain`, `search`, `sitemap`, `scraper` et `downloader`. Une session ne doit pas être partagée entre threads. `main.cpp` gère l’initialisation et le nettoyage globaux.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
