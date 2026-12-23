# `src/core/platform.cpp` — Abstraction Windows / Linux

## Responsabilité

Regroupe les opérations dépendantes du système : conversion UTF-8 et chemins, résolution du dossier de l’exécutable, changement du répertoire courant, rattachement à la console, destination par défaut, sélection de dossier, ouverture du gestionnaire de fichiers/navigateur et affichage d’erreurs. Le code comporte des implémentations Windows et Linux. Certaines fonctions, notamment la boîte de dialogue de sélection de dossier, peuvent être indisponibles sous Linux.

## Interfaces et fonctionnement

Le fichier d’implémentation réalise les fonctions déclarées dans l’en-tête correspondant. Les détails internes (callbacks, validations, parcours et gestion des erreurs) restent dans le `.cpp` afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/platform.h`. Utilisé par les points d’entrée CLI et GUI ainsi que par les modules qui manipulent les chemins, la console ou les opérations système. Cette couche isole les appels Win32 et POSIX. La CLI s’appuie sur cette abstraction pour fonctionner sous Windows et Linux ; la GUI reste Windows uniquement à ce stade.

## Points à retenir

- Ce module du core est compilé avec les deux cibles : `MangaCV2` et `mangacv2-cli`.
- Les traitements longs doivent respecter le `TaskContext` lorsqu’il est fourni : journaliser, publier la progression et vérifier l’annulation.
- Les chemins persistants et temporaires sont centralisés dans `include/config.h`.
