# `src/screen_search.cpp` — Recherche et sélection des chapitres

## Responsabilité

Dessine l’écran de recherche, les résultats et les scans disponibles, puis l’écran des chapitres. Traite la saisie, le choix du mode direct/local, la sélection individuelle ou globale des chapitres et le lancement du téléchargement.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/screens.h`; routé par `screens.cpp`. Lit et modifie les champs de `App`, utilise `layout` et `gfx`; les opérations réseau sont déclenchées par les méthodes de `App`, pas directement par le rendu.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
