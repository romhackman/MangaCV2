# `include/config.h` — config

## Rôle

Constantes globales de fenêtre, versions, chemins de données et URL de base.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace cfg`
  - **Fenêtre** : `WINDOW_W` (`1000`), `WINDOW_H` (`700`)
  - **Identité & versions** : `APP_NAME` (`"MangaCV2"`), `APP_VERSION` (`"v0.2.3"`), `CORE_VERSION` (`"v0.2.5"`), `CLI_VERSION` (`"v0.1.1"`), `APP_CREATOR` (`"by romhackman"`)
  - **Chemins de fichiers** *(relatifs au dossier de l'exécutable)* : `FONT_PATH` (`"data/font/yoruka.ttf"`), `SETTINGS_FILE` (`"settings.json"`), `DOMAIN_FILE` (`"data/domaine.json"`), `HERITAGE_FILE` (`"data/heritage.json"`), `LOG_FILE` (`"last_run.log"`)
  - **Dossiers** : `TEMP_DIR` (`"temp"`), `SCAN_DIR` (`"scan"`), `DATA_TEMP_DIR` (`"data/temp"`)
  - **URLs** : `PORTAL_URL` (`"https://anime-sama.pw"`), `DEFAULT_BASE` (`"https://anime-sama.to"`)

## Dépendances et liens

En-tête de constantes partagées ; pas de fichier `.cpp` dédié.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md), les chemins/versions dans [`config.md`](config.md) et la palette de couleurs de l'interface dans [`gui_config.md`](gui_config.md).

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les constantes.
- Tous les chemins sont relatifs au dossier de l'exécutable (le programme s'y place au démarrage).
- `DEFAULT_BASE` n'est utilisé que tant que `data/domaine.json` n'existe pas ; `PORTAL_URL` sert de page d'entrée redirigeant vers le domaine courant.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.