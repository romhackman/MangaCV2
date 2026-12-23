# `src/cli/c_search.cpp` — Recherche de mangas et sélection d’un résultat

## Responsabilité

Gère les commandes `-f <nom>`, `-f -local <nom>` et `-sl <chiffre>`. Exécute la recherche en ligne ou dans l’index local, affiche les résultats numérotés, sauvegarde la dernière recherche dans `data/last_search.json` et enregistre le manga choisi dans `data/selected_manga.json`.

## Interfaces et fonctionnement

Implémente `run()` et `selectResult()` dans l’espace de noms `search_cli`. Les fonctions internes (sérialisation JSON, validation d’indice positif et affichage de l’aide à la sélection) restent encapsulées dans un espace de noms anonyme.

## Relations avec le reste du projet

Déclaré dans `include/c_search.h` et appelé par `main.cpp`. Utilise `search.h` (`search::loadIndex`, `search::local`, `search::byTitle`, `SearchResult`). Alimente la commande `-sl` puis `c_chapter.cpp` via les fichiers `data/last_search.json` et `data/selected_manga.json`.

## Points à retenir

- Ce fichier fait partie de l’exécutable en ligne de commande `mangacv2-cli`.
- En mode en ligne, `search::byTitle()` reçoit un `TaskContext` relié au drapeau d’interruption `interrupted`.
- La commande `-sl` exige un index numérique strictement positif (base 1) correspondant à une recherche préalable présente dans `data/last_search.json`.