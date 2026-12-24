# Sources de l’interface graphique

L’application graphique utilise SDL2 pour le rendu et les événements, mais son point d’entrée actuel dépend encore des API Windows (`WinMain`, Win32 et COM). Elle n’est donc pas encore multiplateforme, contrairement à la CLI.

- [`app.cpp`](app.md)
- [`gfx.cpp`](gfx.md)
- [`main.cpp`](main.md)
- [`screens.cpp`](screens.md)
- [`screen_home.cpp`](screen_home.md)
- [`screen_search.cpp`](screen_search.md)
- [`screen_progress.cpp`](screen_progress.md)
- [`settings.cpp`](settings.md)
