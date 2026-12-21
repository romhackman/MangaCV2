# `include/http.h` — API HTTP

## Rôle

Déclare `Request`, `Response` et `Session`. Les options couvrent GET/POST, données POST, en-têtes, User-Agent, délais et validation du code HTTP. `Session::download()` écrit directement dans un fichier.

## Éléments publics

L’en-tête documente les types, fonctions et constantes accessibles aux autres unités de compilation. Pour connaître les algorithmes et les détails d’implémentation, consulter le fichier source associé plutôt que recopier son code ici.

## Dépendances et liens

Implémenté par `src/http.cpp`; partagé par les modules réseau. Les sessions sont propres à un thread; `main.cpp` appelle les fonctions globales d’initialisation/nettoyage.

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau ses fonctions ou structures.
- Conserver les types et signatures de l’en-tête comme contrat entre modules.
- Les types partagés sont décrits dans `model.md`; le contexte des traitements asynchrones dans `task.md`.
