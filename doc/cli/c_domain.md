# `src/cli/c_domain.cpp` — Résolution et affichage du domaine courant

## Responsabilité

Analyse les options `-r` et `-d`, affiche le contenu du fichier `data/domaine.json` et orchestre la résolution asynchrone du domaine courant avec affichage en direct des journaux et prise en charge de l’annulation par signal.

## Interfaces et fonctionnement

Le fichier implémente `parseArgs()`, `printDomainJson()` et `runResolve()` dans l’espace de noms `domaine_cli`. Les utilitaires internes (`splitLines`, `printNewLogs`) restent dans un espace de noms anonyme afin de garder l’interface publique compacte. La résolution s’exécute dans une `Task` en arrière-plan scrutée toutes les 50 ms pour afficher les nouveaux logs et propager une demande d’annulation.

## Relations avec le reste du projet

Déclaré dans `include/c_domain.h` et appelé par `main.cpp`. S’appuie sur `domain.h` (`domain::resolve`, `domain::baseUrl`) et `task.h` (`Task`, `TaskContext`, `Logger`). Lit `data/domaine.json` pour l’option `-d`.

## Points à retenir

- Ce fichier fait partie de l’exécutable en ligne de commande `mangacv2-cli`.
- La résolution longue respecte le `TaskContext` : journalisation continue, surveillance de `interrupted` et appel à `task.cancel()`.
- En cas d’échec ou d’annulation, `runResolve()` retourne un code d’erreur non nul (`1`) après avoir attendu la fin propre de la tâche.