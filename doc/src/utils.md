# `src/utils.cpp` — Utilitaires texte, fichiers et HTML

## Responsabilité

Regroupe les fonctions indépendantes de SDL et de Windows : trim/casse, suppression UTF-8 du dernier caractère, formatage d’octets, assainissement de noms, tri naturel, encodage URL et petites fonctions d’extraction/nettoyage HTML.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/utils.h`. Réutilisé par la plupart des modules métier, réseau, stockage et rendu. Évite de dupliquer les traitements de chaînes.

## Points à retenir

- Ce fichier fait partie de l’exécutable principal `MangaCV2` (sauf mention contraire dans la documentation des workers historiques).
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
