# `include/c_download.h` — Téléchargement et export PDF CLI

## Rôle

Déclare le point d’entrée de la commande `-dc [-o <destination>]` dans l’espace de noms `download_cli`, gérant la préparation, la confirmation interactive et l’exécution du téléchargement[cite: 7, 14].

## Éléments publics

Expose la fonction `download_cli::run(int argc, char* argv[], int flagIndex, const std::filesystem::path& launchDir, std::atomic<bool>& interrupted)`[cite: 14]. Pour connaître la gestion de la barre de progression et du pipeline de téléchargement, consulter `src/c_download.cpp`[cite: 7].

## Dépendances et liens

Inclut `<atomic>` et `<filesystem>`[cite: 14]. Implémenté par `src/c_download.cpp`; consommé par `src/main.cpp`[cite: 1, 7].

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau `download_cli::run`[cite: 14].
- Conserver la signature de l’en-tête comme contrat entre `main.cpp` et le module de téléchargement[cite: 1, 14].
- `launchDir` doit contenir le répertoire d’où l’utilisateur a lancé la commande (avant le changement de répertoire vers celui de l’exécutable)[cite: 1, 14].