# `include/domain.h` — domain

## Rôle

API de résolution du domaine Anime-Sama et accès à l’URL de base.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace domain`
- `bool resolve(TaskContext& ctx, std::string& extension, std::string& error);`
- `bool loadBaseUrl(std::string& baseUrl, std::string& error);`
- `std::string baseUrl();`

## Dépendances et liens

Implémentation : `src/core/domain.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
