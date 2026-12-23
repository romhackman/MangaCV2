# `include/c_chapter.h` — Récupération et sélection des chapitres CLI

## Rôle

Déclare les fonctions de l’espace de noms `chapter_cli` permettant de récupérer les chapitres d’un scan (depuis `data/selected_manga.json` ou directement via une URL) et d’appliquer une spécification de sélection (`""`, `"1, 5, 9"`, `"15^25"`)[cite: 13].

## Éléments publics

Expose `chapter_cli::run()` et `chapter_cli::runForUrl()`, toutes deux avec un paramètre optionnel `selectionSpec`[cite: 13]. Pour connaître l’analyse syntaxique de la sélection et la mise en cache dans `data/last_chapters.json`, consulter `src/c_chapter.cpp`[cite: 6].

## Dépendances et liens

Inclut `<atomic>` et `<string>`[cite: 13]. Implémenté par `src/c_chapter.cpp`; consommé par `src/main.cpp`[cite: 1, 6].

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions[cite: 13].
- Conserver les types et paramètres par défaut comme contrat entre modules[cite: 13].
- Laisser `selectionSpec` vide pour traiter l’ensemble des chapitres disponibles du scan[cite: 13].