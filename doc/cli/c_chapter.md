# `src/cli/c_chapter.cpp` — Récupération et sélection des chapitres

## Responsabilité

Récupère la liste des chapitres et le nombre d’images pour le scan sélectionné (ou une URL donnée), analyse la syntaxe de sélection (`"1, 5, 9"`, `"15^25"` ou combinaison), affiche le résumé complet ou filtré et sauvegarde le tout dans `data/last_chapters.json`.

## Interfaces et fonctionnement

Implémente `runForUrl()` et `run()` dans l’espace de noms `chapter_cli`. Les fonctions utilitaires internes (`trim`, `parsePositiveNumber`, `parseSelection`, `loadSelectedScanUrl`, `saveChaptersToJson`) restent dans un espace de noms anonyme afin de garder l’interface publique compacte.

## Relations avec le reste du projet

Déclaré dans `include/c_chapter.h` et appelé par `main.cpp` (options `-sl` et `-ch`). S’appuie sur `model.h`, `scraper.h`, `task.h` et `nlohmann/json.hpp`. Lit `data/selected_manga.json` et écrit `data/last_chapters.json` (consommé ensuite par `c_download.cpp`).

## Points à retenir

- Ce fichier fait partie de l’exécutable en ligne de commande `mangacv2-cli`.
- La récupération via `scraper::fetch()` respecte le `TaskContext` fourni (`Logger`, `Progress`, `interrupted`).
- Les indices de chapitres exposés à l’utilisateur et enregistrés dans `selected_chapters` sont en base 1.