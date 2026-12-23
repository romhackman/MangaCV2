# `src/cli/main.cpp` — Point d'entrée de l'interface en ligne de commande (CLI)

## Responsabilité

Point d’entrée principal de `mangacv2-cli`. Gère l’initialisation du répertoire de travail sur celui de l’exécutable tout en mémorisant le dossier de lancement, intercepte le signal `SIGINT` (Ctrl+C) et route les arguments de la ligne de commande vers les différents modules CLI (`-h`/`--help`, `-v`/`--version`, `-sitemap`, `-f`, `-sl`, `-clear`, `-ch`, `-dc`, `-d`, `-r`).

## Interfaces et fonctionnement

La fonction `main()` évalue les options par ordre de priorité : aide et version d’abord, puis positionnement dans le dossier de l’exécutable via `setExeDirectory()`, installation du gestionnaire de signal `handleSigint`, et enfin dispatch vers le module correspondant. Les détails internes (récupération multiplateforme du chemin de l’exécutable sous Windows/Linux et drapeau atomique d’interruption `g_interrupted`) restent encapsulés dans un espace de noms anonyme.

## Relations avec le reste du projet

Orchestre l’ensemble des modules CLI en incluant `config.h`, `c_chapter.h`, `c_domain.h`, `c_download.h`, `c_help.h`, `c_search.h`, `c_sitemap.h` et `c_storage.h`. Utilise `cfg::CLI_VERSION` pour l’affichage de la version et transmet le drapeau `g_interrupted` ainsi que `launchDirectory` aux commandes concernées.

## Points à retenir

- Ce fichier constitue le point d’entrée de l’exécutable en ligne de commande `mangacv2-cli`.
- Les traitements longs doivent respecter le drapeau atomique `g_interrupted` (transmis via `TaskContext`) afin de gérer proprement l’annulation par Ctrl+C.
- Le répertoire courant est basculé vers celui de l’exécutable au démarrage, mais le dossier d’appel initial (`launchDirectory`) est conservé pour la destination par défaut de la commande `-dc`.