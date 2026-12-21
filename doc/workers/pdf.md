# `workers/pdf.cpp` — Ancien exécutable de génération PDF

## Rôle historique

Ancienne version autonome qui transformait les images de chapitres en PDF et écrivait ses résultats dans les répertoires attendus par l’ancienne chaîne.

## Place dans la version actuelle

Remplacé par `src/pdf_builder.cpp` (`include/pdf_builder.h`), appelé par `src/pipeline.cpp`. Non inclus dans la liste des sources de CMake pour l’exécutable courant.

## Pourquoi le conserver ?

Ces sources aident à comprendre l’évolution du projet et peuvent servir de référence lors d’une comparaison ou d’une migration. Elles ne constituent pas le chemin d’exécution actuel. Éviter de maintenir deux implémentations divergentes : toute évolution fonctionnelle doit d’abord viser le module `src/` correspondant.
