# `src/core/downloader.cpp` — Téléchargement des images de chapitres

## Responsabilité

Télécharge les images des chapitres choisis vers un répertoire temporaire organisé par manga et chapitre. Suit les compteurs de chapitres/images, vérifie les réponses téléchargées et publie la progression.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/downloader.h`. Appelé par `pipeline.cpp`; utilise `http` pour les transferts, `platform` pour les chemins indépendants du système et `utils` pour les noms de fichiers.

## Points à retenir

- Ce module du core est partagé par les cibles `MangaCV2` et `mangacv2-cli`.
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
