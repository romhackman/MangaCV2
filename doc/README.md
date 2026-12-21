
# Documentation technique — MangaCV2

Cette documentation décrit les responsabilités des fichiers, leurs interfaces et leurs relations. Elle privilégie l’architecture et les flux de données : elle ne recopie pas intégralement les sources C++. Pour les détails exacts d’une fonction, se reporter au `.h` puis au `.cpp` correspondant.

## Arborescence documentée

- [`src/`](src/README.md) : implémentation de l’application actuelle.
  - [app.md](src/app.md)
  - [domain.md](src/domain.md)
  - [downloader.md](src/downloader.md)
  - [gfx.md](src/gfx.md)
  - [http.md](src/http.md)
  - [main.md](src/main.md)
  - [pdf_builder.md](src/pdf_builder.md)
  - [pipeline.md](src/pipeline.md)
  - [platform.md](src/platform.md)
  - [scraper.md](src/scraper.md)
  - [screens.md](src/screens.md)
  - [screen_home.md](src/screen_home.md)
  - [screen_progress.md](src/screen_progress.md)
  - [screen_search.md](src/screen_search.md)
  - [search.md](src/search.md)
  - [settings.md](src/settings.md)
  - [sitemap.md](src/sitemap.md)
  - [storage.md](src/storage.md)
  - [task.md](src/task.md)
  - [utils.md](src/utils.md)

- [`include/`](include/README.md) : contrats publics, structures et constantes.
  - [app.md](include/app.md)
  - [config.md](include/config.md)
  - [domain.md](include/domain.md)
  - [downloader.md](include/downloader.md)
  - [gfx.md](include/gfx.md)
  - [http.md](include/http.md)
  - [layout.md](include/layout.md)
  - [model.md](include/model.md)
  - [nanosvg.md](include/nanosvg.md)
  - [nanosvgrast.md](include/nanosvgrast.md)
  - [pdf_builder.md](include/pdf_builder.md)
  - [pipeline.md](include/pipeline.md)
  - [platform.md](include/platform.md)
  - [scraper.md](include/scraper.md)
  - [screens.md](include/screens.md)
  - [search.md](include/search.md)
  - [settings.md](include/settings.md)
  - [sitemap.md](include/sitemap.md)
  - [storage.md](include/storage.md)
  - [task.md](include/task.md)
  - [utils.md](include/utils.md)

- [`workers/`](workers/README.md) : anciens exécutables autonomes conservés comme historique.
  - [domaine.md](workers/domaine.md)
  - [download.md](workers/download.md)
  - [pdf.md](workers/pdf.md)
  - [preprocess.md](workers/preprocess.md)
  - [scraper.md](workers/scraper.md)
  - [search.md](workers/search.md)

## Vue d’ensemble

```text
main.cpp
  └─ App (app.cpp) ── screens.cpp ── screen_home / screen_search / screen_progress
       ├─ settings.cpp             ├─ gfx.cpp + layout.h + config.h
       ├─ storage.cpp              └─ platform.cpp
       ├─ domain.cpp ── http.cpp
       ├─ sitemap.cpp ── http.cpp ── data/heritage.json ── search.cpp
       ├─ search.cpp ── domain.cpp / http.cpp
       ├─ scraper.cpp ── http.cpp ── ScrapeResult
       └─ pipeline.cpp
            ├─ downloader.cpp ── http.cpp ── images temporaires
            ├─ pdf_builder.cpp ── libharu ── PDF intermédiaires
            └─ storage.cpp ── copie vers la bibliothèque

Task / TaskContext / Logger / Progress encadrent les opérations longues.
```

## Parcours fonctionnels

### 1. Démarrage et interface

`src/main.cpp` initialise les dépendances et la fenêtre SDL2. Il crée l’état `App`, puis distribue les événements au module `screens`. Le routeur sélectionne le module d’écran selon `App::screen`. Le rendu s’appuie sur `gfx` et les coordonnées définies dans `include/layout.h`.

### 2. Recherche directe

L’utilisateur saisit un titre dans l’écran de recherche. `App` lance une `Task` ; `search::byTitle()` interroge le site et renvoie des `SearchResult`. Si l’utilisateur choisit une fiche, `search::scanChoices()` récupère les scans disponibles. Le choix du scan conduit à `scraper::fetch()`, qui produit un `ScrapeResult`.

### 3. Recherche locale

La préparation de l’index est assurée par `sitemap::buildIndex()`, qui écrit `data/heritage.json`. `search::loadIndex()` charge cette base, puis `search::local()` filtre les résultats. Le mode local évite une recherche distante à chaque requête utilisateur, mais l’index doit être actualisé pour intégrer les nouvelles entrées.

### 4. Téléchargement et PDF

`App::startDownload()` transmet les chapitres sélectionnés à `pipeline::runDownload()`. Le pipeline appelle successivement `downloader::run()`, `pdfbuilder::buildAll()` puis `storage::copyTree()`. Le résultat est résumé dans `DownloadOutcome` ; l’accueil peut ensuite rafraîchir la bibliothèque.

### 5. Tâches, progression et annulation

`Task` exécute le travail dans un thread. Le code métier reçoit `TaskContext`, qui donne accès à `Logger`, `Progress` et au drapeau d’annulation. L’interface lit les valeurs atomiques et affiche le journal ainsi que la progression. Une `Session` HTTP ne doit pas être partagée entre threads.

## Fichiers et données persistantes

| Élément | Rôle |
| --- | --- |
| `settings.json` | Préférences utilisateur, dont destination et ouverture après traitement. |
| `data/domaine.json` | Extension du domaine courant détectée. |
| `data/heritage.json` | Index local de mangas/scans issu du sitemap. |
| `last_run.log` | Journal de la dernière exécution sauvegardé par le stockage. |
| `temp/` | Images téléchargées avant conversion PDF. |
| `scan/` | PDF produits avant copie dans la destination finale. |
| `data/temp/` | Données temporaires/cache auxiliaire. |
| `data/font/yoruka.ttf` | Police de l’interface ; une police système peut servir de repli. |

Les chemins sont relatifs au dossier de l’exécutable et centralisés dans `include/config.h`. Le nettoyage du cache doit préserver la police et la base locale.

## Dépendances principales

- **SDL2 / SDL2_ttf** : fenêtre, événements et texte.
- **libcurl** : requêtes HTTP et téléchargements.
- **libharu** : génération des documents PDF.
- **nlohmann/json** : lecture et écriture des données JSON.
- **NanoSVG** : lecture et rasterisation des icônes SVG dans le rendu (`include/nanosvg.h` et `include/nanosvgrast.h`).
- **C++17** : filesystem, threads et primitives du langage.
