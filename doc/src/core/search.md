# `src/core/search.cpp` — Recherche directe et index local

## Responsabilité

Implémente la recherche par titre sur Anime-Sama, l’extraction des choix de scan d’une fiche et la recherche dans l’index JSON local. Les résultats sont convertis en `SearchResult`.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/search.h`. Appelé par `app.cpp`; utilise `domain` pour la base d’URL, `http` pour les requêtes, `utils` pour le texte et `model.h` pour les résultats. `sitemap.cpp` construit l’index local exploité ici.

## Points à retenir

- Ce module du core est partagé par les cibles `MangaCV2` et `mangacv2-cli`.
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
