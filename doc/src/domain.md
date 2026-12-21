# `src/domain.cpp` — Résolution du domaine Anime-Sama

## Responsabilité

Interroge le portail configuré, suit les redirections/liens pertinents et extrait l’extension du domaine à utiliser. La valeur est persistée dans `data/domaine.json`; `baseUrl()` fournit l’URL de base aux autres modules.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/domain.h`. Utilisé par `search.cpp`, `sitemap.cpp` et les opérations réseau qui ont besoin de l’URL actuelle. Repose sur `http` et les utilitaires texte.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
