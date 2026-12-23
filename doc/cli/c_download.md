# `src/cli/c_download.cpp` — Téléchargement, génération PDF et copie

## Responsabilité

Gère la commande `-dc [-o <chemin>]`. Charge les chapitres préparés depuis `data/last_chapters.json`, résout le répertoire de destination, affiche un récapitulatif, demande une confirmation `[y/n]`, exécute le pipeline de téléchargement avec barre de progression console et affiche le bilan final.

## Interfaces et fonctionnement

Implémente `run()` dans l’espace de noms `download_cli`. Encapsule dans un espace de noms anonyme la confirmation interactive (`askConfirmation`), le calcul pondéré de la progression globale (téléchargement 65 %, PDF 25 %, copie 10 %), le thread d’affichage `ConsoleProgressBar` et le chargement JSON (`loadScrapeResultFromJson`).

## Relations avec le reste du projet

Déclaré dans `include/c_download.h` et appelé par `main.cpp`. Utilise `model.h`, `pipeline.h` (`pipeline::runDownload`), `task.h` et `nlohmann/json.hpp`. Lit `data/last_chapters.json` généré par `c_chapter.cpp`.

## Points à retenir

- Ce fichier fait partie de l’exécutable en ligne de commande `mangacv2-cli`.
- Le pipeline reçoit un `TaskContext` relié à `interrupted` et met à jour `Progress` pour alimenter la barre de progression en temps réel.
- Si aucun chapitre n’est explicitement marqué comme sélectionné dans `data/last_chapters.json`, tous les chapitres disponibles sont inclus par défaut.