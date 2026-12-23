# `include/c_sitemap.h` — Construction de la base sitemap CLI

## Rôle

Déclare le point d’entrée de la commande `-sitemap` dans l’espace de noms `sitemap_cli`, chargé de déclencher la construction de l’index local et l’affichage de ses statistiques[cite: 4, 11].

## Éléments publics

Expose la fonction `sitemap_cli::run(std::atomic<bool>& interrupted)`[cite: 11]. Pour connaître le déroulement de la construction et le calcul des statistiques à partir de `data/heritage.json`, consulter `src/c_sitemap.cpp`[cite: 4].

## Dépendances et liens

Inclut `<atomic>`[cite: 11]. Implémenté par `src/c_sitemap.cpp`; consommé par `src/main.cpp`[cite: 1, 4].

## Utilisation / précautions

- Inclure cet en-tête plutôt que déclarer à nouveau `sitemap_cli::run`[cite: 11].
- Conserver la signature de la fonction (incluant la référence non constante vers `std::atomic<bool>`) comme contrat avec `main.cpp`[cite: 1, 11].
- Le drapeau `interrupted` doit être relié au gestionnaire `SIGINT` pour permettre l’annulation propre du traitement[cite: 1, 4].