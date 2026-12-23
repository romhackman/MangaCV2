# `src/cli/c_storage.cpp` — Nettoyage du dossier de données local

## Responsabilité

Implémente la commande `-clear` chargée de supprimer l’ensemble du contenu du dossier `data/` tout en préservant le fichier régulier `data/domaine.json`.

## Interfaces et fonctionnement

Réalise la fonction `clearDataExceptDomain()` dans l’espace de noms `storage_cli`. La comparaison insensible à la casse du nom de fichier repose sur la fonction interne `toLowerAscii()`. L’itération et la suppression récursive utilisent `std::filesystem` avec gestion des codes d’erreur (`std::error_code`) sans lever d’exception.

## Relations avec le reste du projet

Déclaré dans `include/c_storage.h` et appelé par `main.cpp` lors de l’option `-clear`. Agit directement sur le répertoire `data/` utilisé par `c_domain.cpp`, `c_sitemap.cpp`, `c_search.cpp`, `c_chapter.cpp` et `c_download.cpp`.

## Points à retenir

- Ce fichier fait partie de l’exécutable en ligne de commande `mangacv2-cli`.
- `data/domaine.json` est conservé uniquement s’il s’agit d’un fichier régulier (`is_regular_file`).
- Le dossier `data/` est manipulé via un chemin relatif, ce qui repose sur le positionnement préalable du répertoire de travail effectué par `main.cpp`.