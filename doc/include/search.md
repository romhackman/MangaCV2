# `include/search.h` — search

## Rôle

API de recherche distante, de choix de scans et de recherche locale.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace search`
- `bool byTitle(TaskContext& ctx, const std::string& query,`
- `bool scanChoices(TaskContext& ctx, const std::string& animeUrl,`
- `bool loadIndex(nlohmann::json& scans);`
- `std::vector<SearchResult> local(const nlohmann::json& scans, const std::string& query);`

## Dépendances et liens

Implémentation : `src/core/search.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
