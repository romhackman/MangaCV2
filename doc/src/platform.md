# `src/platform.cpp` — Adaptation à Windows

## Responsabilité

Regroupe les opérations dépendantes de Windows : conversion UTF-8/UTF-16, résolution du dossier de l’exécutable, changement du répertoire courant, console parent, sélection de dossier, ouverture de l’explorateur/navigateur et affichage d’erreurs.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/platform.h`. Utilisé par `main`, `http`, `settings`, `storage`, `gfx`, `task` et les modules manipulant des chemins. Cette couche isole les appels Win32.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
