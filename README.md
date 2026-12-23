# MangaCV2

![MangaCV2 Logo](https://github.com/romhackman/MangaCV2/blob/main/resources/logo_app.png?raw=true)

![CLI](https://img.shields.io/badge/CLI-cross--platform-2E8B57) ![GUI](https://img.shields.io/badge/GUI-Windows-0078D6) ![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus) ![SDL2](https://img.shields.io/badge/GUI-SDL2-2E2E2E) ![License](https://img.shields.io/badge/license-MIT-green)

**MangaCV2** est un projet C++17 qui fournit une interface en ligne de commande multiplateforme (`mangacv2-cli`) et une application graphique SDL2 actuellement disponible sous Windows. La CLI et les modules métier associés prennent en charge Windows et Linux ; l’application graphique n’est pas encore multiplateforme. Elle permet de rechercher un manga sur Anime-Sama ou dans un index local, de sélectionner un scan et des chapitres, de télécharger les images et de générer un PDF par chapitre.

> Version du projet : **0.2.6** - CORE multiplateforme (Windows / Linux)
>
> Version source app : **0.2.4** - APP windows 
>
> Version CLI : **0.1.2** — CLI multiplateforme (Windows / Linux)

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
- [Signaler un bug ou demander une amélioration](#signaler-un-bug-ou-demander-une-amélioration)
- [Respect des droits](#respect-des-droits)

## Fonctionnalités

- Recherche directe sur Anime-Sama ou recherche locale dans un index construit à partir du sitemap.
- Sélection d’une fiche puis d’un scan (VF, VOSTFR, etc. selon les données disponibles).
- Récupération des chapitres et sélection individuelle, par plage (`debut^fin`) ou combinaison en CLI.
- Téléchargement des images, création d’un PDF par chapitre et copie vers la bibliothèque choisie.
- Interface SDL2 avec pages Accueil, Paramètres, Recherche, Chapitres et Progression.
- Exécution des opérations longues dans un thread avec journal, progression et annulation (`SIGINT` / `TaskContext`).
- Consultation de la bibliothèque, ouverture des PDF/dossiers depuis l’accueil et nettoyage du cache (ainsi que nettoyage sélectif de `data/` en CLI via `-clear`).
- Commande CLI `update` pour vérifier la dernière release publiée et afficher les moyens de téléchargement (la mise à jour n’est pas installée automatiquement).

## Architecture

Le projet regroupe l’application graphique (`MangaCV2`) et l’interface en ligne de commande (`mangacv2-cli`), toutes deux appuyées sur les modules métier partagés. Les anciens programmes autonomes (`domaine`, `preprocess`, `search`, `scraper`, `download`, `pdf`) ont été intégrés comme modules internes.

```text
MangaCV2/
├── CMakeLists.txt / Makefile
├── include/           En-têtes publics, API, structures et constantes
├── src/
│   ├── app/           Interface graphique SDL2 et gestion de l’application
│   ├── cli/           Point d’entrée et commandes CLI (mangacv2-cli)
│   └── core/          Réseau, recherche, téléchargement, stockage et vérification de release
├── resources/         Icônes, logo et ressources SVG
├── data/
│   └── font/          Police de l’interface
├── doc/               Documentation technique détaillée
│   ├── src/           Documentation des sources app/, cli/ et core/
│   └── include/       Documentation des en-têtes publics
└── dist/              Exécutables compilés (générés)
    ├── app/           MangaCV2.exe
    └── cli/           mangacv2-cli.exe

```

Principaux modules : `src/app/` orchestre les écrans (`screens`/`screen_*`) et les tâches ; `src/cli/` implémente `mangacv2-cli` et ses sous-commandes (`c_help`, `c_domain`, `c_sitemap`, `c_search`, `c_chapter`, `c_download`, `c_storage`) ; `src/core/` contient les services partagés : `http` (libcurl), `domain`, `sitemap`, `search`, `scraper`, `downloader`, `pdf_builder`, `pipeline`, `storage`, `task` (threads, progression et logs) et la vérification de release ; `include/` définit les interfaces et constantes utilisées par ces modules.

## Prérequis

Compilation recommandée sous **MSYS2 UCRT64** avec GCC, CMake, Ninja et Make. Installer les paquets nécessaires :

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja \
          mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-pkgconf \
          mingw-w64-ucrt-x86_64-SDL2 mingw-w64-ucrt-x86_64-SDL2_ttf \
          mingw-w64-ucrt-x86_64-curl mingw-w64-ucrt-x86_64-libharu \
          mingw-w64-ucrt-x86_64-nlohmann-json

```

Le projet requiert C++17, SDL2, SDL2_ttf, libcurl, libharu et nlohmann/json.

## Compilation

Depuis un terminal **MSYS2 UCRT64**, à la racine du dépôt :

```bash
make check
make

```

La configuration CMake fournie dans cette version cible MSYS2 UCRT64 / MinGW et place les exécutables dans `dist/app/MangaCV2.exe` et `dist/cli/mangacv2-cli.exe`. La CLI est conçue pour fonctionner sur Windows et Linux, mais le script CMake et les commandes `make` fournis ici restent configurés pour l’environnement Windows MSYS2 ; une configuration de compilation Linux dédiée reste à prévoir. Pour compiler directement avec CMake/Ninja :

```bash
cmake -S . -B build -G Ninja
cmake --build build

```

L’option CMake `STATIC_LINK` est activée par défaut. `make static` configure explicitement cette variante ; elle nécessite les bibliothèques statiques correspondantes.

### Après compilation

* En liaison dynamique, les DLL requises (SDL2, SDL2_ttf, libcurl, libharu et dépendances) doivent être accessibles à côté des exécutables ou dans `PATH`.
* La police est recherchée dans `data/font/yoruka.ttf`, relativement au dossier de l’exécutable. Si elle manque, l’application peut utiliser une police système de repli.
* Pour les requêtes HTTPS, libcurl peut utiliser son bundle de certificats système ou un fichier de certificats disponible (`cacert.pem` facultatif à côté des exécutables selon la configuration TLS).
* Les ressources `resources/app.ico` et `resources/app.rc` servent à intégrer l’icône Windows lorsqu’elles sont présentes.

## Lancement et utilisation

### Interface graphique (GUI)

1. Démarrer `dist/app/MangaCV2.exe`. Un double-clic ne doit pas ouvrir de console ; lancé depuis un terminal, le programme peut y afficher ses logs.
2. Dans **Paramètres**, choisir si nécessaire le dossier de destination et l’option d’ouverture après traitement.
3. Depuis l’accueil, cliquer sur **Rechercher un manga**.
4. Choisir le mode **Anime-Sama (direct)** ou **Sitemap (base locale)**, saisir le titre puis sélectionner la fiche et le scan.
5. Sélectionner les chapitres souhaités et lancer le téléchargement.
6. Les PDF produits sont copiés dans un dossier portant le nom du manga, dans le répertoire de destination. Ils sont ensuite visibles depuis l’accueil.

### Interface en ligne de commande (CLI)

L’exécutable est `dist/cli/mangacv2-cli.exe` sous Windows. Sous Linux, le binaire CLI compilé pour la plateforme porte le nom `mangacv2-cli` (sans extension `.exe`). Il utilise le dossier de l’exécutable comme répertoire de travail pour les fichiers internes, tout en conservant votre dossier de lancement initial pour interpréter une destination relative passée avec `-dc -o`.

#### Options générales et domaine

```bash
mangacv2-cli.exe -h                 # ou --help : affiche l’aide
mangacv2-cli.exe -v                 # ou --version : affiche la version du CLI
mangacv2-cli.exe -r                 # résout le domaine courant et met à jour la configuration
mangacv2-cli.exe -d                 # affiche le contenu de data/domaine.json
mangacv2-cli.exe -sitemap           # construit la base sitemap (data/heritage.json) et affiche les statistiques
mangacv2-cli.exe -clear             # nettoie data/ sauf domaine.json
mangacv2-cli.exe update             # vérifie la dernière release CLI

```

#### Recherche, sélection de chapitres et téléchargement

```bash
# 1. Rechercher un manga (en ligne ou dans l’index local préparé avec -sitemap)
mangacv2-cli.exe -f "Nom du manga"
mangacv2-cli.exe -f -local "Nom du manga"

# 2. Sélectionner un résultat (enregistre data/selected_manga.json) et récupérer les chapitres
mangacv2-cli.exe -sl 1

# 3. Afficher ou filtrer les chapitres (enregistre data/last_chapters.json)
mangacv2-cli.exe -ch                  # sélection par défaut (tous les chapitres et total d’images)
mangacv2-cli.exe -ch "1, 5, 9"        # chapitres précis (ou : -ch 1 5 9)
mangacv2-cli.exe -ch 15^25            # plage inclusive de chapitres de 15 à 25
mangacv2-cli.exe -ch "1, 5, 15^25"    # combinaison (ou : -ch 1 5 15^25)

# 4. Préparer, confirmer [y/n] et lancer le téléchargement / génération PDF
mangacv2-cli.exe -dc                  # destination : dossier de lancement courant
mangacv2-cli.exe -dc -o "D:\Mangas"   # destination personnalisée

```

Le flux courant est : recherche (`-f`) → sélection du scan (`-sl`) → sélection des chapitres (`-ch`) → téléchargement (`-dc`). Les données intermédiaires sont enregistrées dans `data/`.

#### Vérification de mise à jour

```bash
mangacv2-cli.exe update

```

La commande compare la version locale à l’asset CLI de la dernière release GitHub et affiche l’URL ainsi que des commandes de téléchargement. Elle ne remplace pas l’exécutable et ne décompresse pas l’archive.

## Fichiers et données

Les chemins centraux sont définis dans `include/config.h` et sont relatifs au dossier contenant l’exécutable.

| Chemin | Rôle |
| --- | --- |
| `settings.json` | Préférences utilisateur GUI : destination et ouverture après traitement. |
| `data/domaine.json` | Domaine/extension Anime-Sama courant résolu. |
| `data/heritage.json` | Index local de recherche généré à partir du sitemap. |
| `data/last_search.json` | Derniers résultats de recherche sauvegardés par la CLI (`-f`). |
| `data/selected_manga.json` | Scan sélectionné par la CLI (`-sl`) pour la sélection des chapitres. |
| `data/last_chapters.json` | Chapitres et sélection mis en cache par la CLI (`-ch`) avant `-dc`. |
| `last_run.log` | Journal de la dernière exécution sauvegardé par le stockage. |
| `temp/` | Images téléchargées avant la conversion PDF. |
| `scan/` | PDF intermédiaires avant leur copie vers la bibliothèque finale. |
| `data/temp/` | Données temporaires / cache auxiliaire. |
| `data/font/yoruka.ttf` | Police fournie pour l’interface. |

**Gestion du cache :** le nettoyage du cache depuis l’application conserve la police ainsi que l’index local. En mode CLI, la commande `-clear` supprime les éléments de `data/`, à l’exception du fichier régulier `data/domaine.json` ; elle ne remplace pas le nettoyage général du cache de la GUI.

## Dépannage

| Problème | Vérifications |
| --- | --- |
| `libharu` introuvable | Installer `mingw-w64-ucrt-x86_64-libharu`, puis relancer CMake. |
| DLL manquante | Ajouter `/ucrt64/bin` à la variable d’environnement `PATH` ou placer les DLL nécessaires à côté des exécutables. |
| Le domaine ne répond plus / recherche directe sans résultat | Vérifier la connexion Internet, lancer `-r`, puis vérifier `data/domaine.json` (`-d` en CLI). Consulter également le message affiché sous la recherche et `last_run.log`. |
| Index local incomplet / recherche locale vide | Construire ou actualiser l’index avec `-sitemap` en CLI (ou depuis les paramètres de l’application) et vérifier `data/heritage.json`. |
| Le téléchargement ne démarre pas / aucun chapitre en CLI | Vérifier la présence et la validité de `data/last_search.json`, `data/selected_manga.json` et `data/last_chapters.json`, en respectant l’ordre `-f` → `-sl` → `-ch` → `-dc`. |
| Aucun PDF créé | Consulter `last_run.log` et le bilan CLI affiché par `-dc`. Vérifier les images récupérées et l’espace disque disponible. |
| Problème de certificats HTTPS | Vérifier la configuration TLS de libcurl et la disponibilité d’un bundle CA. |
| Aucun log dans la console | Lancer `./dist/app/MangaCV2.exe` ou `./dist/cli/mangacv2-cli.exe` depuis MSYS2, PowerShell ou CMD. |
| Police absente | Vérifier la présence de `data/font/yoruka.ttf` à côté de l’exécutable, dans l’arborescence `data/font/`. Une police système peut être utilisée en secours. |

## Documentation technique

Le dossier [`doc/`](/doc/README.md) contient une fiche par module actif :

* [`doc/src/app/`](doc/src/app/README.md) : interface graphique et orchestration.
* [`doc/src/core/`](doc/src/core/README.md) : modules métier partagés.
* [`doc/src/cli/`](doc/src/cli/README.md) : commandes de l’interface en ligne de commande (`mangacv2-cli`).
* [`doc/include/`](doc/include/README.md) : en-têtes, contrats, types et constantes.

Les pages décrivent les responsabilités et les relations entre fichiers sans recopier l’intégralité du code source.

## Signaler un bug ou demander une amélioration

Si vous rencontrez un bug, un problème d’installation ou d’utilisation, ou si vous souhaitez proposer une fonctionnalité, demandez la création d’une *issue* sur le dépôt GitHub : [github.com/romhackman/MangaCV2/issues](https://github.com/romhackman/MangaCV2/issues). Décrivez le comportement observé, les étapes permettant de reproduire le problème, le système utilisé (Windows ou Linux pour la CLI, Windows pour la GUI), la version du programme et, si possible, joignez les messages d’erreur ou le fichier `last_run.log`. Évitez d’inclure des informations personnelles ou des jetons d’accès dans les rapports.

## Respect des droits

Respecter les conditions d’utilisation du site source, les droits d’auteur et la réglementation applicable. Utiliser l’application uniquement pour des contenus auxquels vous avez légalement accès.