# `include/pipeline.h` — pipeline

## Rôle

Résultat `DownloadOutcome` et API d’orchestration du téléchargement complet.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `struct DownloadOutcome`
- `namespace pipeline`
- `bool runDownload(TaskContext& ctx, const ScrapeResult& manga, const std::vector<std::string>& chapterNames,`

## Dépendances et liens

Implémentation : `src/core/pipeline.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
