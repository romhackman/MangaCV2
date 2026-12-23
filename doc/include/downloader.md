# `include/downloader.h` — downloader

## Rôle

API de téléchargement des images des chapitres.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace downloader`
- `struct Stats`
- `bool run(TaskContext& ctx, const ScrapeResult& manga, const std::vector<std::string>& names,`

## Dépendances et liens

Implémentation : `src/core/downloader.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
