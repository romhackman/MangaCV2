# `src/settings.cpp` — Chargement et sauvegarde des paramètres

## Responsabilité

Lit et écrit `settings.json`, notamment le dossier de destination et l’option d’ouverture après traitement. En cas de fichier absent ou invalide, les valeurs par défaut sont utilisées.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/settings.h`. `App` charge/sauvegarde ces valeurs; `config.h` fournit le nom du fichier et `platform.h` convertit les chemins Windows.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
