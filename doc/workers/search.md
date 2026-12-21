# `workers/search.cpp` — Ancien worker de recherche

## Rôle historique

Ancien programme en ligne de commande pour recherche par titre ou extraction des scans depuis une URL. Il écrivait les résultats dans `data/search.json` pour que l’interface les relise.

## Place dans la version actuelle

Remplacé par `src/search.cpp` (`include/search.h`) : les résultats sont désormais conservés en mémoire et transmis via `App`/`Task`, sans fichier `search.json`. Non compilé par la cible CMake actuelle.

## Pourquoi le conserver ?

Ces sources aident à comprendre l’évolution du projet et peuvent servir de référence lors d’une comparaison ou d’une migration. Elles ne constituent pas le chemin d’exécution actuel. Éviter de maintenir deux implémentations divergentes : toute évolution fonctionnelle doit d’abord viser le module `src/` correspondant.
