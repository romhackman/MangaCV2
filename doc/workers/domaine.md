# `workers/domaine.cpp` — Ancien exécutable de résolution du domaine

## Rôle historique

Version autonome historique qui contactait le portail Anime-Sama, suivait les redirections/liens et enregistrait le domaine détecté dans un JSON. Dans l’architecture actuelle, cette responsabilité est portée par `src/domain.cpp` et l’API `include/domain.h`.

## Place dans la version actuelle

Ce fichier n’est pas listé dans les sources compilées par `CMakeLists.txt`. Il est conservé comme référence de l’ancienne architecture à processus séparés; ne pas le modifier en pensant changer le comportement de l’application actuelle.

## Pourquoi le conserver ?

Ces sources aident à comprendre l’évolution du projet et peuvent servir de référence lors d’une comparaison ou d’une migration. Elles ne constituent pas le chemin d’exécution actuel. Éviter de maintenir deux implémentations divergentes : toute évolution fonctionnelle doit d’abord viser le module `src/` correspondant.
