# `src/core/storage.cpp` — Bibliothèque, cache et copie

## Responsabilité

Calcule les tailles, vide les répertoires temporaires sans supprimer la police ni l’index, liste les dossiers/PDF de la bibliothèque, détecte les PDF déjà présents et copie récursivement les résultats avec progression.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/storage.h`. Utilisé par `App` pour l’accueil et le cache, et par `pipeline.cpp` pour copier les PDF. Utilise `platform`, `config`, `utils` et `TaskContext`.

## Points à retenir

- Ce module du core est partagé par les cibles `MangaCV2` et `mangacv2-cli`.
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
