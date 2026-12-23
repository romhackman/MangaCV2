# MangaCV2

![MangaCV2 Logo](https://github.com/romhackman/MangaCV2/blob/main/resources/logo_app.png?raw=true)

![Platform](https://img.shields.io/badge/platform-Windows-0078D6) ![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus) ![SDL2](https://img.shields.io/badge/GUI-SDL2-2E2E2E) ![License](https://img.shields.io/badge/license-MIT-green)

**MangaCV2** est une application Windows en C++17 avec interface graphique SDL2 et interface en ligne de commande (`mangacv2-cli`). Elle permet de rechercher un manga sur Anime-Sama ou dans un index local, de sélectionner un scan et des chapitres, de télécharger les images et de générer un PDF par chapitre.

## Sommaire

- [Fonctionnalités](#fonctionnalités)
- [Architecture](#architecture)
- [Prérequis](#prérequis)
- [Compilation](#compilation)
- [Lancement et utilisation](#lancement-et-utilisation)
- [Fichiers et données](#fichiers-et-données)
- [Dépannage](#dépannage)
- [Documentation technique](#documentation-technique)
- [Respect des droits](#respect-des-droits)

## Fonctionnalités

- Recherche directe sur Anime-Sama ou recherche locale dans un index construit à partir du sitemap.
- Sélection d’une fiche puis d’un scan (VF, VOSTFR, etc. selon les données du site).
- Récupération des chapitres et sélection individuelle, par plage (`début^fin`) ou combinaison en CLI.
- Téléchargement des images, création d’un PDF par chapitre et copie vers la bibliothèque choisie.
- Interface SDL2 avec accueil, paramètres, recherche, sélection des chapitres et progression.
- Exécution des opérations longues dans un thread avec journal, progression et annulation.
- Consultation de la bibliothèque, ouverture des PDF/dossiers et nettoyage du cache.
- Commande CLI `update` pour vérifier la dernière release publiée et afficher les moyens de téléchargement. La mise à jour n’est pas installée automatiquement.

## Architecture

Le dépôt contient deux exécutables qui partagent les modules métier :

```text
MangaCV2/
├── CMakeLists.txt / Makefile
├── include/             En-têtes publics, structures et constantes
├── src/
│   ├── app/             Interface graphique SDL2
│   ├── cli/             Point d’entrée et commandes CLI
│   └── core/            Réseau, recherche, téléchargement et stockage
├── resources/           Icônes, logos et ressources SVG
├── data/font/           Police de l’interface
└── doc/                 Documentation technique détaillée
```

`src/app/` orchestre les écrans et les tâches. `src/cli/` implémente `mangacv2-cli`. `src/core/` contient les services partagés : domaine, HTTP, sitemap, recherche, scraping, téléchargement, génération PDF, pipeline, stockage, tâches et vérification de release. `include/` définit les interfaces utilisées par ces modules.

## Prérequis

Compilation prévue sous **MSYS2 UCRT64** avec GCC, CMake, Ninja et Make. Installer les paquets nécessaires :

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja \
          mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-pkgconf \
          mingw-w64-ucrt-x86_64-SDL2 mingw-w64-ucrt-x86_64-SDL2_ttf \
          mingw-w64-ucrt-x86_64-curl mingw-w64-ucrt-x86_64-libharu \
          mingw-w64-ucrt-x86_64-nlohmann-json
```

Le projet utilise C++17, SDL2, SDL2_ttf, libcurl, libharu et nlohmann/json.

## Compilation

Depuis un terminal **MSYS2 UCRT64**, à la racine du dépôt :

```bash
make check
make
```

CMake place les exécutables dans `dist/app/MangaCV2.exe` et `dist/cli/mangacv2-cli.exe`. Compilation directe :

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

L’option CMake `STATIC_LINK` est activée par défaut. `make static` configure explicitement cette variante ; elle nécessite les bibliothèques statiques correspondantes.

### Après compilation

- En liaison dynamique, les DLL requises doivent être accessibles à côté des exécutables ou dans `PATH`.
- La police est recherchée dans `data/font/yoruka.ttf`, relativement au dossier de l’exécutable.
- Pour les requêtes HTTPS, libcurl peut utiliser son bundle de certificats système ou un fichier de certificats disponible selon la configuration.

## Lancement et utilisation

### Interface graphique (GUI)

1. Démarrer `dist/app/MangaCV2.exe`.
2. Dans **Paramètres**, choisir le dossier de destination et l’option d’ouverture après traitement.
3. Depuis l’accueil, lancer une recherche.
4. Choisir la recherche directe ou l’index sitemap local, puis sélectionner la fiche et le scan.
5. Sélectionner les chapitres et lancer le téléchargement.
6. Les PDF sont copiés dans la bibliothèque de destination et peuvent être consultés depuis l’accueil.

### Interface en ligne de commande (CLI)

L’exécutable est `dist/cli/mangacv2-cli.exe`. Il utilise le dossier de l’exécutable comme répertoire de travail pour les fichiers internes. Le dossier depuis lequel la commande a été lancée est conservé pour interpréter une destination relative passée avec `-dc -o`.

#### Options générales et domaine

```bash
mangacv2-cli.exe -h                 # aide
mangacv2-cli.exe --help             # aide
mangacv2-cli.exe -v                 # version du CLI
mangacv2-cli.exe -r                 # résout le domaine courant
mangacv2-cli.exe -d                 # affiche data/domaine.json
mangacv2-cli.exe -sitemap           # construit data/heritage.json
mangacv2-cli.exe -clear             # nettoie data/ sauf domaine.json
mangacv2-cli.exe update             # vérifie la dernière release CLI
```

#### Recherche et sélection

```bash
mangacv2-cli.exe -f "titre"         # recherche distante
mangacv2-cli.exe -f -local "titre"  # recherche dans l’index local
mangacv2-cli.exe -sl 2               # sélectionne le résultat 2 et récupère ses chapitres
```

La recherche locale nécessite un index préparé au préalable avec `-sitemap`.

#### Chapitres et téléchargement

```bash
mangacv2-cli.exe -ch                # utilise la sélection par défaut
mangacv2-cli.exe -ch 1 5 9          # chapitres individuels
mangacv2-cli.exe -ch 15^25          # plage inclusive
mangacv2-cli.exe -ch 1 5 15^25      # combinaison
mangacv2-cli.exe -dc                # lance le pipeline
mangacv2-cli.exe -dc -o "D:\Mangas" # définit une destination
```

Le flux courant est : recherche (`-f`), sélection du scan (`-sl`), sélection des chapitres (`-ch`), puis téléchargement (`-dc`). Les données intermédiaires sont enregistrées dans `data/`.

#### Vérification de mise à jour

```bash
mangacv2-cli.exe update
```

La commande compare la version locale à l’asset CLI de la dernière release GitHub et affiche l’URL ainsi que des commandes de téléchargement. Elle ne remplace pas l’exécutable et ne décompresse pas l’archive.

## Fichiers et données

| Chemin | Rôle |
| --- | --- |
| `settings.json` | Préférences GUI : destination et ouverture après traitement. |
| `data/domaine.json` | Domaine/extension courant résolu. |
| `data/heritage.json` | Index local construit depuis le sitemap. |
| `data/last_search.json` | Résultats de la dernière recherche CLI. |
| `data/selected_manga.json` | Scan sélectionné pour le flux CLI. |
| `data/last_chapters.json` | Chapitres et sélection préparés pour le téléchargement CLI. |
| `last_run.log` | Journal de la dernière exécution sauvegardé par le stockage. |
| `temp/` | Images téléchargées avant conversion PDF. |
| `scan/` | PDF intermédiaires avant copie vers la bibliothèque. |
| `data/temp/` | Données temporaires/cache auxiliaire. |
| `data/font/yoruka.ttf` | Police fournie pour l’interface. |

Les chemins centraux sont définis dans `include/config.h` et sont relatifs au dossier de l’exécutable. La commande `-clear` supprime les éléments de `data/` sauf le fichier régulier `domaine.json` ; elle ne remplace pas le nettoyage général du cache de la GUI.

## Dépannage

| Problème | Vérification |
| --- | --- |
| La recherche locale ne renvoie rien | Construire ou actualiser l’index avec `-sitemap` et vérifier `data/heritage.json`. |
| Le domaine ne répond plus | Lancer `-r`, puis vérifier `data/domaine.json` et la connexion réseau. |
| Le téléchargement ne démarre pas | Vérifier le flux `-f` → `-sl` → `-ch` → `-dc` et les fichiers JSON intermédiaires. |
| Aucun PDF n’est créé | Consulter `last_run.log`, le bilan CLI et les images récupérées ; vérifier l’espace disque. |
| Problème de certificats HTTPS | Vérifier la configuration TLS de libcurl et la disponibilité d’un bundle CA. |
| Police absente | Vérifier `data/font/yoruka.ttf` à côté de l’exécutable, dans l’arborescence `data/font/`. |

## Documentation technique

Le dossier [`doc/`](doc/README.md) contient une fiche par module actif :

- [`doc/src/app/`](doc/src/app/README.md) : interface graphique et orchestration.
- [`doc/src/core/`](doc/src/core/README.md) : modules métier partagés.
- [`doc/cli/`](doc/cli/README.md) : commandes de l’interface en ligne de commande.
- [`doc/include/`](doc/include/README.md) : en-têtes, contrats, types et constantes.

Les pages décrivent les responsabilités et les relations entre fichiers sans recopier l’intégralité du code.

## Respect des droits

Respecter les conditions d’utilisation du site source, les droits d’auteur et la réglementation applicable. Utiliser l’application uniquement pour des contenus auxquels vous avez légalement accès.
