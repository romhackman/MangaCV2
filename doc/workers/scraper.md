# `workers/scraper.cpp` — Ancien worker d’extraction des chapitres

## Rôle historique

Ancienne version autonome qui chargeait une page de scan, récupérait les informations du manga et interrogeait les données du site pour obtenir les chapitres et leurs images.

## Place dans la version actuelle

Remplacé par `src/scraper.cpp` (`include/scraper.h`) et les structures de `include/model.h`. Non compilé dans l’exécutable principal.

## Pourquoi le conserver ?

Ces sources aident à comprendre l’évolution du projet et peuvent servir de référence lors d’une comparaison ou d’une migration. Elles ne constituent pas le chemin d’exécution actuel. Éviter de maintenir deux implémentations divergentes : toute évolution fonctionnelle doit d’abord viser le module `src/` correspondant.
