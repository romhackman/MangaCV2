# `include/c_storage.h` — Nettoyage du stockage local CLI

## Rôle

Déclare la fonction de l’espace de noms `storage_cli` chargée de vider le dossier `data/` tout en conservant le fichier `domaine.json`[cite: 15].

## Éléments publics

Expose `storage_cli::clearDataExceptDomain()`, retournant `0` en cas de succès et `1` en cas d’erreur[cite: 15]. Pour connaître la logique de filtrage et de suppression récursive, consulter `src/c_storage.cpp`[cite: 8].

## Dépendances et liens

Aucune dépendance d’en-tête externe ou interne (hors `#pragma once`)[cite: 15]. Implémenté par `src/c_storage.cpp`; consommé par `src/main.cpp`[cite: 1, 8].

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau `clearDataExceptDomain()`[cite: 15].
- Conserver la signature et la convention de code de retour (`0` / `1`) comme contrat entre modules[cite: 15].
- S’assurer que le répertoire courant pointe vers le dossier racine de l’exécutable avant d’appeler cette fonction[cite: 1, 8].