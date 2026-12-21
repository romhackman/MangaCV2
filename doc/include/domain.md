# `include/domain.h` — API de résolution du domaine

## Rôle

Expose `resolve()` pour trouver et enregistrer l’extension du domaine, `loadBaseUrl()` pour charger la valeur persistée et `baseUrl()` pour obtenir une URL utilisable avec repli par défaut.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Implémenté par `src/domain.cpp`; consommé par `search.cpp` et `sitemap.cpp`. Utilise `TaskContext` et `http` en interne.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
