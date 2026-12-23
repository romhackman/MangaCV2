# `include/c_help.h` — Détection et affichage de l’aide CLI

## Rôle

Déclare les fonctions de l’espace de noms `cli` permettant d’identifier les drapeaux d’aide (`-h`, `--help`) et d’afficher la documentation d’utilisation de `mangacv2-cli` sur la sortie standard[cite: 9].

## Éléments publics

Expose `isHelpFlag(const char* arg)` et `printHelp(const char* progName)` dans l’espace de noms `cli`[cite: 9]. Pour connaître le texte complet affiché et le détail de la détection, consulter `src/c_help.cpp`[cite: 2].

## Dépendances et liens

Aucune dépendance d’en-tête externe ou interne (hors `#pragma once`)[cite: 9]. Implémenté par `src/c_help.cpp`; consommé par `src/main.cpp`[cite: 1, 2].

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions[cite: 9].
- Conserver les signatures de `isHelpFlag` et `printHelp` comme contrat entre `main.cpp` et le module d’aide[cite: 1, 9].
- Passer `argv[0]` à `printHelp` pour afficher correctement le nom de l’exécutable invoqué[cite: 1, 2].