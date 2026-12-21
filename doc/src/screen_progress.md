# `src/screen_progress.cpp` — Écrans de progression et résultat

## Responsabilité

Affiche les écrans de préparation de l’index, récupération des chapitres, téléchargement, fin et erreur. Lit l’état de `Task`, les informations de progression et les journaux; gère les interactions de navigation/annulation via les fonctions communes.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/screens.h`; routé par `screens.cpp`. Dépend de `App`, `Task`, `gfx`, `layout`, `config` et `utils`.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
