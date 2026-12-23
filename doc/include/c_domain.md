# `include/c_domain.h` — Résolution et affichage du domaine CLI

## Rôle

Déclare la structure `Options` et les fonctions de l’espace de noms `domaine_cli` permettant d’analyser les drapeaux `-r` et `-d`, d’afficher le contenu brut de `data/domaine.json` et d’exécuter la résolution du domaine avec suivi des logs et interruption (`SIGINT`)[cite: 10].

## Éléments publics

Expose `domaine_cli::Options` (champs `resolve` et `domain`), `parseArgs()`, `printDomainJson()` (avec `relativePath = "data/domaine.json"` par défaut) et `runResolve()`[cite: 10]. Pour connaître les algorithmes de parsing et de scrutation de la tâche asynchrone, consulter `src/c_domain.cpp`[cite: 3].

## Dépendances et liens

Inclut `<atomic>` et `<string>`[cite: 10]. Implémenté par `src/c_domain.cpp`; consommé par `src/main.cpp`[cite: 1, 3].

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures[cite: 10].
- Conserver les types et signatures de l’en-tête comme contrat entre modules[cite: 10].
- Fournir un `std::atomic<bool>` partagé avec le gestionnaire de signal `SIGINT` lors de l’appel à `runResolve()`[cite: 1, 10].