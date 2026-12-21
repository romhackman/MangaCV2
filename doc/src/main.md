# `src/main.cpp` — Point d’entrée et boucle SDL

## Responsabilité

Initialise Windows/COM, SDL, le rendu et libcurl, prépare le répertoire de travail de l’exécutable, puis exécute la boucle d’événements. Distribue les événements clavier/souris à l’application et aux écrans, puis libère les ressources.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Construit `App` (défini dans `include/app.h`) et utilise `screens`, `gfx`, `platform`, `http` et `utils`. C’est le point d’entrée compilé par CMake.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
