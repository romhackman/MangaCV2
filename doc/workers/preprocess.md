# `workers/preprocess.cpp` — Ancien worker de préparation de la base

## Rôle historique

Ancien programme de prétraitement : récupérait le sitemap, filtrait les URLs de catalogue et construisait les fichiers JSON servant à la recherche locale.

## Place dans la version actuelle

La fonction actuelle est dans `src/sitemap.cpp` et l’interface `include/sitemap.h`; l’index est exploité par `src/search.cpp`. Ce fichier historique n’est pas compilé par CMake.

## Pourquoi le conserver ?

Ces sources aident à comprendre l’évolution du projet et peuvent servir de référence lors d’une comparaison ou d’une migration. Elles ne constituent pas le chemin d’exécution actuel. Éviter de maintenir deux implémentations divergentes : toute évolution fonctionnelle doit d’abord viser le module `src/` correspondant.
