# `src/scraper.cpp` — Extraction des chapitres d’un scan

## Responsabilité

Récupère la page d’un scan et les données associées, puis construit un `ScrapeResult` contenant le titre, l’identifiant, l’URL de base des images et la liste des chapitres.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/scraper.h`. Appelé après le choix d’un scan dans `app.cpp`. Utilise `http` pour les pages/API et `utils` pour le nettoyage/extraction HTML.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
