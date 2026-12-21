# MangaCV2

![MangaCV2 Logo](https://github.com/romhackman/MangaCV2/blob/main/resources/logo_app.png?raw=true)

![Platform](https://img.shields.io/badge/platform-Windows-0078D6) ![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus) ![SDL2](https://img.shields.io/badge/GUI-SDL2-2E2E2E) ![License](https://img.shields.io/badge/license-MIT-green)

**MangaCV2** est une application Windows en C++17 avec interface SDL2. Elle permet de rechercher un manga sur Anime-Sama ou dans un index local, de choisir un scan et des chapitres, de télécharger les images et de générer un PDF par chapitre.

> Version du projet documenté : **0.2.3** (le numéro de version affiché dans les sources peut évoluer séparément).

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

- Recherche directe sur Anime-Sama ou recherche dans un index local créé à partir du sitemap.
- Choix d’une fiche puis d’un scan (VF, VOSTFR, etc. selon les données disponibles).
- Récupération et sélection des chapitres.
- Téléchargement des images, création d’un PDF par chapitre et copie vers la bibliothèque choisie.
- Interface SDL2 avec pages Accueil, Paramètres, Recherche, Chapitres et Progression.
- Exécution des opérations longues dans un thread avec journal, progression et annulation.
- Gestion du cache et ouverture des PDF/dossiers depuis l’accueil.

## Architecture

L’application actuelle est un seul exécutable. Les anciens programmes autonomes (`domaine`, `preprocess`, `search`, `scraper`, `download`, `pdf`) ont été intégrés comme modules internes.

```text
MangaCV2/
├── CMakeLists.txt / Makefile
├── include/           API et structures C++
├── src/
│   ├── app/            Interface graphique et gestion de l’application
│   └── core/           Logique métier, réseau et traitement des mangas
├── workers/            Anciennes versions autonomes (référence historique)
├── resources/          Icône, logo et icônes SVG
├── data/
│   └── font/           Police de l’interface
├── doc/
│   ├── app/             Documentation des modules applicatifs
│   └── core/            Documentation des modules métier
└── dist/               Exécutable compilé (généré)
```

Principaux modules : `app` orchestre les écrans et les tâches; `screens`/`screen_*` affichent l’interface; `http` gère libcurl; `domain`, `sitemap`, `search` et `scraper` gèrent la recherche et les données Anime-Sama; `downloader`, `pdf_builder` et `pipeline` produisent les PDF; `storage` gère cache et bibliothèque; `task` gère threads, progression et logs.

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

La cible produit `dist/MangaCV2.exe`. Pour compiler directement avec CMake/Ninja :

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

Une variante statique est disponible avec `make static` si les bibliothèques statiques nécessaires sont installées.

### Après compilation

- En compilation dynamique, les DLL requises (SDL2, SDL2_ttf, libcurl, libharu et dépendances) doivent être accessibles à côté de l’exécutable ou dans `PATH`.
- Placer `yoruka.ttf` dans `dist/data/font/`. Si elle manque, l’application peut utiliser une police système de repli.
- `cacert.pem` à côté de l’exécutable est facultatif selon la configuration TLS de libcurl.
- Les ressources `resources/app.ico` et `resources/app.rc` servent à intégrer l’icône Windows lorsqu’elles sont présentes.

## Lancement et utilisation

1. Démarrer `dist/MangaCV2.exe`. Un double-clic ne doit pas ouvrir de console; lancé depuis un terminal, le programme peut y afficher ses logs.
2. Dans **Paramètres**, choisir si nécessaire le dossier de destination et l’option d’ouverture après traitement.
3. Depuis l’accueil, cliquer sur **Rechercher un manga**.
4. Choisir le mode **Anime-Sama (direct)** ou **Sitemap (base locale)**, saisir le titre puis sélectionner le résultat et le scan.
5. Sélectionner les chapitres souhaités et lancer le téléchargement.
6. Les PDF produits sont copiés dans un dossier portant le nom du manga, dans le répertoire de destination. Ils sont ensuite visibles depuis l’accueil.

## Fichiers et données

Les chemins sont relatifs au dossier de l’exécutable :

| Fichier/dossier | Description |
|---|---|
| `settings.json` | Paramètres utilisateur. |
| `data/domaine.json` | Domaine Anime-Sama détecté. |
| `data/heritage.json` | Index local de recherche construit depuis le sitemap. |
| `last_run.log` | Journal de la dernière exécution. |
| `temp/` | Images téléchargées avant création des PDF. |
| `scan/` | PDF de travail avant copie finale. |
| `data/temp/` | Cache temporaire auxiliaire. |
| `data/font/yoruka.ttf` | Police de l’interface. |

Le nettoyage du cache est conçu pour conserver la police et l’index local.

## Dépannage

| Problème | Vérifications |
|---|---|
| `libharu` introuvable | Installer `mingw-w64-ucrt-x86_64-libharu`, puis relancer CMake. |
| DLL manquante | Ajouter `/ucrt64/bin` au `PATH` ou placer les DLL nécessaires à côté de l’exécutable. |
| Recherche directe sans résultat | Vérifier la connexion et le domaine courant; consulter le message sous la recherche et `last_run.log`. |
| Index local incomplet | Ouvrir Paramètres et lancer la mise à jour de la base. |
| Aucun PDF créé | Consulter `last_run.log`; vérifier les images récupérées et l’espace disque. |
| Aucun log dans la console | Lancer `./dist/MangaCV2.exe` depuis MSYS2/PowerShell/CMD. |
| Police absente | Vérifier `data/font/yoruka.ttf`; une police système peut être utilisée en secours. |

## Documentation technique

Le dossier [`doc/`](doc/README.md) contient une fiche par fichier du projet :

- [`doc/src/`](doc/src/README.md) : rôle et fonctionnement de chaque implémentation `.cpp`.
- [`doc/include/`](doc/include/README.md) : API, types et dépendances de chaque en-tête `.h`.
- [`doc/workers/`](doc/workers/README.md) : explication des anciens workers et correspondance avec les modules actuels.

Les fiches expliquent les liens entre fichiers sans recopier l’intégralité du code source.

## Respect des droits

Respecter les conditions d’utilisation du site source, les droits d’auteur et la réglementation applicable. Utiliser l’application uniquement pour des contenus auxquels vous avez légalement accès.
