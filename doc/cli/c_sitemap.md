# `src/cli/c_sitemap.cpp` — Construction de la base sitemap et statistiques

## Responsabilité

Lance la construction de l’index sitemap local via `sitemap::buildIndex()` puis lit `data/heritage.json` afin d’afficher le nombre total de mangas et de scans indexés.

## Interfaces et fonctionnement

Implémente la fonction `run()` dans l’espace de noms `sitemap_cli`. Instancie un `Logger`, un `Progress` et un `TaskContext` relié au drapeau d’interruption, puis exploite `nlohmann::json` pour parcourir l’objet `"scan"` de `data/heritage.json` et calculer les statistiques.

## Relations avec le reste du projet

Déclaré dans `include/c_sitemap.h` et appelé par `main.cpp` lors de l’option `-sitemap`. Dépend de `sitemap.h` et de `nlohmann/json.hpp`. Lit le fichier persistant `data/heritage.json`.

## Points à retenir

- Ce fichier fait partie de l’exécutable en ligne de commande `mangacv2-cli`.
- Le traitement long reçoit un `TaskContext` relié à `interrupted` pour permettre la journalisation et l’annulation.
- Les chemins de données (`data/heritage.json`) sont actuellement utilisés en dur dans l’implémentation.