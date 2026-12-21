# `src/screens.cpp` — Routeur des écrans

## Responsabilité

Fournit le point d’entrée commun `render()` et `click()`, dessine l’en-tête partagé et délègue à l’implémentation de l’écran correspondant à `App::screen`.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/screens.h`. Appelé depuis la boucle de `main.cpp`; délègue à `screen_home.cpp`, `screen_search.cpp` et `screen_progress.cpp`.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
