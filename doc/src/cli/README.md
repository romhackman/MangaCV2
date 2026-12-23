# Sources C++ de l’interface en ligne de commande

La CLI (`mangacv2-cli`) est conçue pour être multiplateforme (Windows et Linux). Elle s’appuie sur les modules partagés de `src/core/`, notamment `platform.cpp`, qui isole les différences de système. L’application graphique documentée dans `src/app/` reste pour le moment Windows uniquement. Le script CMake livré dans cette version est encore configuré pour MSYS2 UCRT64 ; la configuration de compilation Linux doit être adaptée.

- [`main.cpp`](main.md)
- [`c_help.cpp`](c_help.md)
- [`c_domain.cpp`](c_domain.md)
- [`c_sitemap.cpp`](c_sitemap.md)
- [`c_search.cpp`](c_search.md)
- [`c_chapter.cpp`](c_chapter.md)
- [`c_download.cpp`](c_download.md)
- [`c_storage.cpp`](c_storage.md)
- [`c_update.cpp`](c_update.md)
