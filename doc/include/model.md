# `include/model.h` — Structures métier partagées

## Rôle

Définit `SearchResult` (identifiant, URL, indication de choix de scan), `Chapter` (nom, nombre d’images, sélection) et `ScrapeResult` (source, titre, URL d’images, chapitres).

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Types échangés entre `search`, `scraper`, `downloader`, `pipeline` et `App`. Les définitions sont des données simples, sans logique réseau ou UI.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
