# `include/pdf_builder.h` — pdf_builder

## Rôle

API de création d’un PDF par chapitre et de génération groupée.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace pdfbuilder`
- `bool createPdf(TaskContext& ctx, const std::filesystem::path& chapterFolder,`
- `bool buildAll(TaskContext& ctx, const std::filesystem::path& tempDir,`

## Dépendances et liens

Implémentation : `src/core/pdf_builder.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
