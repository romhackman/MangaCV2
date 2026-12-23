# MangaCV2

![MangaCV2 Logo](https://github.com/romhackman/MangaCV2/blob/main/resources/logo_app.png?raw=true)

![Platform](https://img.shields.io/badge/platform-Windows-0078D6) ![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus) ![SDL2](https://img.shields.io/badge/GUI-SDL2-2E2E2E) ![License](https://img.shields.io/badge/license-MIT-green)

**MangaCV2** est une application Windows en C++17 avec interface SDL2, accompagnée d’une interface en ligne de commande (`mangacv2-cli`). Elle permet de rechercher un manga sur Anime-Sama ou dans un index local, de choisir un scan et des chapitres, de télécharger les images et de générer un PDF par chapitre[cite: 1, 2, 5, 6, 7].

> Version du projet : **0.2.4** ajoute de mangacv2-cli et de ça doc et une nouvelle achitecture.
> Version source app **0.2.3** ajoute de svg a la place de bouton refont des btn ui
> Version cli **0.1.0** premier version de l'outil cli

## Sommaire

- [Fonctionnalités](#fonctionnalités)
- [Architecture](#architecture)
- [Prérequis](#prérequis)
- [Compilation](#compilation)
- [Lancement et utilisation](#lancement-et-utilisation)
  - [Interface graphique (GUI)](#interface-graphique-gui)
  - [Interface en ligne de commande (CLI)](#interface-en-ligne-de-commande-cli)
- [Fichiers et données](#fichiers-et-données)
- [Dépannage](#dépannage)
- [Documentation technique](#documentation-technique)
- [Respect des droits](#respect-des-droits)

## Fonctionnalités

- Recherche directe sur Anime-Sama ou recherche dans un index local créé à partir du sitemap[cite: 2, 4, 5].
- Choix d’une fiche puis d’un scan (VF, VOSTFR, etc. selon les données disponibles).
- Récupération et sélection des chapitres (chapitres précis, plages `debut^fin` ou combinaisons en CLI)[cite: 2, 6].
- Téléchargement des images, création d’un PDF par chapitre et copie vers la bibliothèque choisie[cite: 7].
- Interface SDL2 avec pages Accueil, Paramètres, Recherche, Chapitres et Progression.
- Exécution des opérations longues dans un thread avec journal, progression et annulation (`SIGINT` / `TaskContext`)[cite: 1, 3, 7].
- Gestion du cache et ouverture des PDF/dossiers depuis l’accueil, ainsi que nettoyage sélectif de `data/` en CLI (`-clear`)[cite: 1, 2, 8].

## Architecture

Le projet regroupe l’application graphique (`MangaCV2`) et l’interface en ligne de commande (`mangacv2-cli`), toutes deux appuyées sur les modules métier partagés[cite: 1, 5, 7]. Les anciens programmes autonomes (`domaine`, `preprocess`, `search`, `scraper`, `download`, `pdf`) ont été intégrés comme modules internes[cite: 1, 3, 4, 5, 6, 7].

```text
MangaCV2/
├── CMakeLists.txt / Makefile
├── include/           API et structures C++
├── src/
│   ├── app/            Interface graphique et gestion de l’application
│   ├── cli/            Point d’entrée et commandes CLI (mangacv2-cli)
│   └── core/           Logique métier, réseau et traitement des mangas
├── workers/            Anciennes versions autonomes (référence historique)
├── resources/          Icône, logo et icônes SVG
├── data/
│   └── font/           Police de l’interface
├── doc/
│   ├── app/            Documentation des modules applicatifs
│   ├── cli/            Documentation des modules CLI
│   ├── core/           Documentation des modules métier
│   └── include/        Documentation des en-têtes publics
└── dist/               Exécutables compilés (générés)

```

Principaux modules : `app` orchestre les écrans et les tâches; `screens`/`screen_*` affichent l’interface; `c_*` gère les sous-commandes CLI (`c_help`, `c_domain`, `c_sitemap`, `c_search`, `c_chapter`, `c_download`, `c_storage`); `http` gère libcurl; `domain`, `sitemap`, `search` et `scraper` gèrent la recherche et les données Anime-Sama; `downloader`, `pdf_builder` et `pipeline` produisent les PDF; `storage` gère cache et bibliothèque; `task` gère threads, progression et logs.

## Prérequis

Compilation recommandée sous **MSYS2 UCRT64** avec CMake/Ninja ou Make. Installer les paquets :

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja \
          mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-pkgconf \
          mingw-w64-ucrt-x86_64-SDL2 mingw-w64-ucrt-x86_64-SDL2_ttf \
          mingw-w64-ucrt-x86_64-curl mingw-w64-ucrt-x86_64-libharu \
          mingw-w64-ucrt-x86_64-nlohmann-json

```

Le projet requiert notamment SDL2, SDL2_ttf, libcurl, libharu et nlohmann/json. Le compilateur doit prendre en charge C++17.

## Compilation

Depuis le terminal **MSYS2 UCRT64**, à la racine du dépôt :

```bash
make check
make

```

La cible produit les exécutables dans `dist/` (dont `dist/MangaCV2.exe` et `dist/mangacv2-cli.exe`). Pour compiler directement avec CMake/Ninja :

```bash
cmake -S . -B build -G Ninja
cmake --build build

```

Une variante statique est disponible avec `make static` si les bibliothèques statiques nécessaires sont installées.

### Après compilation

* En compilation dynamique, les DLL requises (SDL2, SDL2_ttf, libcurl, libharu et dépendances) doivent être accessibles à côté des exécutables ou dans `PATH`.
* Placer `yoruka.ttf` dans `dist/data/font/`. Si elle manque, l’application peut utiliser une police système de repli.
* `cacert.pem` à côté des exécutables est facultatif selon la configuration TLS de libcurl.
* Les ressources `resources/app.ico` et `resources/app.rc` servent à intégrer l’icône Windows lorsqu’elles sont présentes.

## Lancement et utilisation

### Interface graphique (GUI)

1. Démarrer `dist/MangaCV2.exe`. Un double-clic ne doit pas ouvrir de console; lancé depuis un terminal, le programme peut y afficher ses logs.
2. Dans **Paramètres**, choisir si nécessaire le dossier de destination et l’option d’ouverture après traitement.
3. Depuis l’accueil, cliquer sur **Rechercher un manga**.
4. Choisir le mode **Anime-Sama (direct)** ou **Sitemap (base locale)**, saisir le titre puis sélectionner le résultat et le scan.
5. Sélectionner les chapitres souhaités et lancer le téléchargement.
6. Les PDF produits sont copiés dans un dossier portant le nom du manga, dans le répertoire de destination. Ils sont ensuite visibles depuis l’accueil.

### Interface en ligne de commande (CLI)

L’exécutable `mangacv2-cli` (ou `mangacv2-cli.exe`) se positionne automatiquement dans le dossier de l’exécutable tout en conservant votre dossier de lancement initial pour les chemins relatifs de destination (`-dc -o`).

#### Options générales et domaine

```bash
mangacv2-cli.exe -h            # ou --help : affiche l'aide[cite: 1, 2]
mangacv2-cli.exe -v            # ou --version : affiche la version du CLI[cite: 1, 2]
mangacv2-cli.exe -r            # résout le domaine courant et met à jour la configuration[cite: 1, 2]
mangacv2-cli.exe -d            # affiche le contenu de data/domaine.json[cite: 1, 2, 3]
mangacv2-cli.exe -sitemap      # construit la base sitemap et affiche les statistiques[cite: 1, 2, 4]
mangacv2-cli.exe -clear        # supprime le contenu de data/ sauf domaine.json[cite: 1, 2, 8]

```

#### Recherche, sélection de chapitres et téléchargement

```bash
# 1. Rechercher un manga (en ligne ou dans l'index local)
mangacv2-cli.exe -f "Nom du manga"
mangacv2-cli.exe -f -local "Nom du manga"[cite: 1, 2, 5]

# 2. Sélectionner un résultat (enregistre data/selected_manga.json) et lancer la recherche des chapitres
mangacv2-cli.exe -sl 1[cite: 1, 2, 5]

# 3. Afficher ou filtrer les chapitres (enregistre data/last_chapters.json)
mangacv2-cli.exe -ch                  # tous les chapitres et le total d'images[cite: 1, 2, 6]
mangacv2-cli.exe -ch "1, 5, 9"        # chapitres précis[cite: 1, 2, 6]
mangacv2-cli.exe -ch 15^25            # plage de chapitres de 15 à 25[cite: 1, 2, 6]
mangacv2-cli.exe -ch "1, 5, 15^25"    # combinaison chapitres précis et plage[cite: 1, 2, 6]

# 4. Préparer, confirmer [y/n] et lancer le téléchargement / génération PDF
mangacv2-cli.exe -dc                  # destination : dossier de lancement courant[cite: 1, 2, 7]
mangacv2-cli.exe -dc -o "C:\Mangas"   # destination personnalisée[cite: 1, 2, 7]

```

## Fichiers et données

Les chemins indiqués sont relatifs au dossier contenant l’exécutable.

| Fichier / dossier | Description |
|---|---|
| `settings.json` | Paramètres utilisateur. |
| `data/domaine.json` | Domaine Anime-Sama détecté. |
| `data/heritage.json` | Index local de recherche généré à partir du sitemap. |
| `data/last_search.json` | Derniers résultats de recherche sauvegardés par la CLI (`-f`). |
| `data/selected_manga.json` | Scan sélectionné par la CLI (`-sl`) pour l’étape de sélection des chapitres. |
| `data/last_chapters.json` | Chapitres et sélection mis en cache par la CLI (`-ch`) avant l'exécution de `-dc`. |
| `last_run.log` | Journal de la dernière exécution. |
| `temp/` | Images téléchargées avant la génération des PDF. |
| `scan/` | PDF temporaires avant leur copie vers le dossier final. |
| `data/temp/` | Cache temporaire auxiliaire. |
| `data/font/yoruka.ttf` | Police utilisée par l’interface. |

**Gestion du cache :** le nettoyage du cache depuis l’application conserve la police ainsi que l’index local. En revanche, en mode CLI, l’option `-clear` supprime le contenu de `data/`, à l’exception de `data/domaine.json`.

## Dépannage

| Problème | Vérifications |
|---|---|
| `libharu` introuvable | Installer `mingw-w64-ucrt-x86_64-libharu`, puis relancer CMake. |
| DLL manquante | Ajouter `/ucrt64/bin` à la variable d’environnement `PATH` ou placer les DLL nécessaires à côté des exécutables. |
| Recherche directe sans résultat | Vérifier la connexion Internet et le domaine courant (`-r` / `-d` en CLI). Consulter également le message affiché sous la recherche et le fichier `last_run.log`. |
| Index local incomplet | Lancer `-sitemap` en CLI ou ouvrir les paramètres de l’application et démarrer la mise à jour de la base. |
| Aucune recherche, aucun scan ou aucun chapitre en CLI | Vérifier la présence et la validité des fichiers `data/last_search.json`, `data/selected_manga.json` et `data/last_chapters.json`, en respectant l'ordre d'exécution `-f` → `-sl` → `-ch` → `-dc`. |
| Aucun PDF créé | Consulter `last_run.log` et le bilan affiché par `-dc`. Vérifier également les images récupérées et l'espace disque disponible. |
| Aucun log dans la console | Lancer `./dist/MangaCV2.exe` ou `mangacv2-cli.exe` depuis MSYS2, PowerShell ou CMD. |
| Police absente | Vérifier la présence de `data/font/yoruka.ttf`. Une police système peut être utilisée en solution de secours. |

## Documentation technique

Le dossier [`doc/`](https://www.google.com/search?q=doc/README.md) contient une fiche par fichier du projet :

* [`doc/src/`](https://www.google.com/search?q=doc/src/README.md) : rôle et fonctionnement de chaque implémentation `.cpp`.
* [`doc/cli/`](https://www.google.com/search?q=doc/cli/README.md) : rôle et fonctionnement de l’interface en ligne de commande (`mangacv2-cli`).
* [`doc/core/`](https://www.google.com/search?q=doc/core/README.md) : logique métier, réseau et traitement des mangas.
* [`doc/include/`](https://www.google.com/search?q=doc/include/README.md) : API, types et dépendances de chaque en-tête `.h`.

Les fiches expliquent les liens entre fichiers sans recopier l’intégralité du code source.

## Respect des droits

Respecter les conditions d’utilisation du site source, les droits d’auteur et la réglementation applicable. Utiliser l’application uniquement pour des contenus auxquels vous avez légalement accès.