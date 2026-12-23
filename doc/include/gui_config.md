# `include/gui_config.h` — gui_config

## Rôle

Palette de couleurs RGBA (`SDL_Color`) centralisée pour l'interface graphique SDL2.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace color`
  - **Surfaces & structure** :
    - `BG` `{ 18, 18, 24, 255 }` — fond principal de la fenêtre
    - `PANEL` `{ 28, 28, 38, 255 }` — fond des panneaux / conteneurs
    - `INPUT` `{ 40, 40, 52, 255 }` — fond des champs de saisie
    - `CHECKBOX` `{ 55, 55, 70, 255 }` — fond des cases à cocher
    - `BORDER` `{ 90, 90, 110, 255 }` — bordures et séparateurs
  - **Boutons & interactions** :
    - `BUTTON` `{ 70, 90, 180, 255 }` — bouton par défaut
    - `HOVER` `{ 90, 115, 220, 255 }` — état survolé des boutons
    - `DANGER` `{ 160, 50, 50, 255 }` — action destructrice / critique
    - `DANGER_HI` `{ 200, 70, 70, 255 }` — survol d'une action destructrice
  - **Texte** :
    - `TEXT` `{ 235, 235, 240, 255 }` — texte principal
    - `MUTED` `{ 150, 150, 160, 255 }` — texte secondaire / atténué
  - **États** :
    - `SEARCHING` `{ 190, 55, 55, 255 }` — indicateur de recherche / cours
    - `FINISHED` `{ 50, 180, 100, 255 }` — indicateur de succès / terminé

## Dépendances et liens

Dépend de `<SDL2/SDL.h>` pour le type `SDL_Color`. Pas de fichier `.cpp` dédié.

Les constantes globales (dimensions de fenêtre, chemins, versions, URLs) sont regroupées dans [`config.md`](config.md).

## Utilisation / précautions

- Inclure cet en-tête uniquement dans les modules liés à l'interface graphique afin d'éviter une dépendance inutile à SDL2 dans le cœur ou la CLI.
- Utiliser les constantes de `namespace color` plutôt que coder des valeurs RGBA en dur pour garder un thème cohérent.