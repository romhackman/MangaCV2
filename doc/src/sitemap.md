# `src/sitemap.cpp` — Construction de l’index local

## Responsabilité

Télécharge et analyse le sitemap du site, collecte les entrées de catalogue/scans pertinentes et écrit la base locale `data/heritage.json`. Cette base permet une recherche sans interroger le moteur distant à chaque saisie.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/sitemap.h`. Déclenché depuis les paramètres via `app.cpp`; utilise `domain`, `http`, `utils` et `config`. L’index est ensuite chargé/recherché par `search.cpp`.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
