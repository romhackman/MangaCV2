# `src/pdf_builder.cpp` — Création des PDF

## Responsabilité

Parcourt les images d’un dossier de chapitre, les charge et les place sur des pages PDF avec libharu. `buildAll()` traite les dossiers temporaires, produit les PDF dans le dossier de scan et met à jour le nombre de PDF créés.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/pdf_builder.h`. Appelé par `pipeline.cpp` après `downloader.cpp`. Utilise `platform` et `utils` pour les chemins et noms; la progression/annulation vient de `TaskContext`.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
