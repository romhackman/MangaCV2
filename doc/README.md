# Documentation technique — MangaCV2

Cette documentation décrit les responsabilités des fichiers, leurs interfaces et leurs relations. Elle privilégie l’architecture et les flux de données : elle ne recopie pas intégralement les sources C++. Pour les détails exacts d’une fonction, se reporter au `.h` puis au `.cpp` correspondant.

## Arborescence documentée

- [`src/app`](src/app/README.md) : interface graphique et gestion de l’application.
  - [app.md](src/app/app.md)
  - [gfx.md](src/app/gfx.md)
  - [main.md](src/app/main.md)
  - [platform.md](src/app/platform.md)
  - [screens.md](src/app/screens.md)
  - [screen_home.md](src/app/screen_home.md)
  - [screen_progress.md](src/app/screen_progress.md)
  - [screen_search.md](src/app/screen_search.md)
  - [settings.md](src/app/settings.md)
  - [task.md](src/app/task.md)
  - [utils.md](src/app/utils.md)

- [`cli/`](cli/README.md) : interface en ligne de commande (`mangacv2-cli`).
  - [c_chapter.md](cli/c_chapter.md)
  - [c_domain.md](cli/c_domain.md)
  - [c_download.md](cli/c_download.md)
  - [c_help.md](cli/c_help.md)
  - [c_search.md](cli/c_search.md)
  - [c_sitemap.md](cli/c_sitemap.md)
  - [c_storage.md](cli/c_storage.md)
  - [main.md](cli/main.md)

- [`src/core`](src/core/README.md) : logique métier, gestion des données, réseau et traitement des mangas.
  - [domain.md](src/core/domain.md)
  - [downloader.md](src/core/downloader.md)
  - [http.md](src/core/http.md)
  - [pdf_builder.md](src/core/pdf_builder.md)
  - [pipeline.md](src/core/pipeline.md)
  - [scraper.md](src/core/scraper.md)
  - [search.md](src/core/search.md)
  - [sitemap.md](src/core/sitemap.md)
  - [storage.md](src/core/storage.md)

- [`include/`](include/README.md) : contrats publics, structures et constantes.
  - [app.md](include/app.md)
  - [c_chapter.md](include/c_chapter.md)
  - [c_domain.md](include/c_domain.md)
  - [c_download.md](include/c_download.md)
  - [c_help.md](include/c_help.md)
  - [c_search.md](include/c_search.md)
  - [c_sitemap.md](include/c_sitemap.md)
  - [c_storage.md](include/c_storage.md)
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
src/app/main.cpp
  └─ App (src/app/app.cpp)
       ├─ screens.cpp
       │    ├─ screen_home.cpp
       │    ├─ screen_search.cpp
       │    └─ screen_progress.cpp
       ├─ settings.cpp
       ├─ task.cpp
       ├─ gfx.cpp + include/layout.h + include/config.h
       ├─ platform.cpp
       └─ utils.cpp

cli/main.cpp (mangacv2-cli)
  ├─ c_help.cpp      (-h, --help, -v, --version)
  ├─ c_domain.cpp    (-r, -d) ── domain.cpp
  ├─ c_sitemap.cpp   (-sitemap) ── sitemap.cpp ── data/heritage.json
  ├─ c_search.cpp    (-f, -f -local, -sl) ── search.cpp ── data/last_search.json / data/selected_manga.json
  ├─ c_chapter.cpp   (-ch) ── scraper.cpp ── data/last_chapters.json
  ├─ c_download.cpp  (-dc [-o]) ── pipeline.cpp
  └─ c_storage.cpp   (-clear) ── nettoyage de data/ (sauf domaine.json)

src/core/
  ├─ storage.cpp
  ├─ domain.cpp ── http.cpp
  ├─ sitemap.cpp ── http.cpp ── data/heritage.json
  ├─ search.cpp ── domain.cpp / http.cpp
  ├─ scraper.cpp ── http.cpp ── ScrapeResult
  ├─ downloader.cpp ── http.cpp ── images temporaires
  ├─ pdf_builder.cpp ── libharu ── PDF intermédiaires
  └─ pipeline.cpp
       ├─ downloader.cpp
       ├─ pdf_builder.cpp
       └─ storage.cpp ── copie vers la bibliothèque

Task / TaskContext / Logger / Progress encadrent les opérations longues.
```

## Parcours fonctionnels

### 1. Démarrage et interface

`src/app/main.cpp` initialise les dépendances et la fenêtre SDL2. Il crée l’état `App`, puis distribue les événements au module `screens`. Le routeur sélectionne le module d’écran selon `App::screen`. Le rendu s’appuie sur `gfx` et les coordonnées définies dans `include/layout.h`.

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
