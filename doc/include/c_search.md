# `include/c_search.h` — Recherche de mangas et sélection CLI

## Rôle

Déclare les fonctions de l’espace de noms `search_cli` permettant de lancer une recherche en ligne ou locale (`-f`, `-f -local`) et de sélectionner un résultat par son indice (`-sl`)[cite: 5, 12].

## Éléments publics

Expose `search_cli::run(int argc, char* argv[], int flagIndex, std::atomic<bool>& interrupted)` et `search_cli::selectResult(int argc, char* argv[], int flagIndex)`[cite: 12]. Pour connaître les détails de sérialisation JSON et de validation d’indice, consulter `src/c_search.cpp`[cite: 5].

## Dépendances et liens

Inclut `<atomic>`[cite: 12]. Implémenté par `src/c_search.cpp`; consommé par `src/main.cpp`[cite: 1, 5].

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions[cite: 12].
- Conserver les signatures de `run` et `selectResult` comme contrat entre `main.cpp` et le module de recherche[cite: 1, 12].
- `flagIndex` doit pointer vers l’index exact du drapeau `-f` ou `-sl` dans `argv`[cite: 1, 5].