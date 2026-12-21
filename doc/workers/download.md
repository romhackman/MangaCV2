# `workers/download.cpp` — Ancien exécutable de téléchargement

## Rôle historique

Ancienne version autonome qui lisait les données préparées par les autres exécutables et téléchargeait les images des chapitres vers le stockage temporaire.

## Place dans la version actuelle

Remplacé dans le programme actuel par `src/downloader.cpp` (`include/downloader.h`), appelé dans le pipeline `src/pipeline.cpp`. Ce fichier worker historique n’est pas compilé dans la cible principale.

## Pourquoi le conserver ?

Ces sources aident à comprendre l’évolution du projet et peuvent servir de référence lors d’une comparaison ou d’une migration. Elles ne constituent pas le chemin d’exécution actuel. Éviter de maintenir deux implémentations divergentes : toute évolution fonctionnelle doit d’abord viser le module `src/` correspondant.
