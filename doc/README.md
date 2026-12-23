# Documentation technique — MangaCV2

Cette documentation décrit les fichiers C++ réellement présents dans l’archive. Elle distingue les en-têtes publics (`include/`), les implémentations de l’interface (`src/app/`), les modules métier partagés (`src/core/`) et les commandes CLI (`src/cli/`). Elle résume les responsabilités et les relations sans recopier le code source.

## Arborescence documentée

- [`src/app/`](src/app/README.md) : fenêtre, rendu, écrans et orchestration GUI.
- [`src/core/`](src/core/README.md) : réseau, domaine, sitemap, recherche, scraping, téléchargement, PDF, stockage, tâches et mise à jour.
- [`src/cli/`](src/cli/README.md) : point d’entrée et commandes de `mangacv2-cli`.
- [`include/`](include/README.md) : contrats, structures, constantes et bibliothèques intégrées.

## Vue d’ensemble

```text
MangaCV2 (GUI)
  src/app/main.cpp
    └─ App (app.cpp)
       ├─ screens.cpp
       │  ├─ screen_home.cpp
       │  ├─ screen_search.cpp
       │  └─ screen_progress.cpp
       ├─ gfx.cpp / settings.cpp
       └─ modules src/core/

mangacv2-cli
  src/cli/main.cpp
    ├─ c_help.cpp / c_domain.cpp
    ├─ c_sitemap.cpp / c_search.cpp / c_chapter.cpp
    ├─ c_download.cpp / c_storage.cpp / c_update.cpp
    └─ modules src/core/

src/core/
  domain → http
  sitemap → http → data/heritage.json
  search → domain/http + index local
  scraper → ScrapeResult
  downloader → images temporaires
  pdf_builder → PDF par chapitre
  pipeline → downloader + pdf_builder + storage
  task → journal, progression et annulation
  update → API GitHub Releases
```

## Parcours fonctionnels

### 1. Démarrage GUI

`src/app/main.cpp` initialise SDL2/SDL_ttf et la fenêtre, puis lance la boucle d’événements. `App` conserve l’état et `screens` route rendu et interactions. `gfx` fournit les primitives de dessin.

### 2. Recherche

Le mode direct utilise `search::byTitle()`. Le mode local charge l’index `data/heritage.json` créé par `sitemap::buildIndex()`, puis appelle `search::local()`. Les choix de scans sont ensuite récupérés avant l’extraction des chapitres par `scraper::fetch()`.

### 3. Téléchargement et PDF

La GUI et la CLI réutilisent `pipeline::runDownload()`. Le pipeline télécharge les images, construit les PDF par chapitre et copie les résultats dans la destination. `DownloadOutcome` résume les fichiers produits, copiés et manquants.

### 4. Tâches et annulation

`Task` exécute les opérations longues dans un thread. `TaskContext` donne accès à `Logger`, `Progress` et au drapeau d’annulation. La CLI relie ce mécanisme à Ctrl+C ; la GUI affiche la progression et les logs.

### 5. Mise à jour CLI

La commande `update` récupère les informations de la dernière release GitHub et compare la version de l’asset CLI à `cfg::CLI_VERSION`. Elle affiche un lien et des commandes de téléchargement ; elle n’installe pas automatiquement l’archive.

## Données et chemins

Les chemins centraux sont définis dans `include/config.h` : `settings.json`, `data/domaine.json`, `data/heritage.json`, `last_run.log`, `temp/`, `scan/` et `data/temp/`. Les chemins sont relatifs au dossier de l’exécutable pour les opérations applicatives. La police fournie est `data/font/yoruka.ttf`.

## Versions déclarées dans le code

Les constantes présentes dans `include/config.h` sont `APP_VERSION = v0.2.3`, `CORE_VERSION = v0.2.5` et `CLI_VERSION = v0.1.1`. Elles sont indépendantes de la version inscrite dans le README racine.
