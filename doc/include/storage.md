# `include/storage.h` — storage

## Rôle

Structures de bibliothèque et API de gestion du cache, logs, listes et copies.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `struct FolderEntry`
- `struct PdfEntry`
- `namespace storage`
- `std::uintmax_t folderSize(const std::filesystem::path& p);`
- `std::uintmax_t cacheSize();                     // temp/ + scan/ + data/temp/`
- `void clearCache();                              // garde la police et la base de recherche`
- `void writeRunLog(const std::string& text);`
- `std::vector<FolderEntry> listFolders(const std::filesystem::path& root);`
- `std::vector<PdfEntry>    listPdfs(const std::filesystem::path& folder);`
- `bool pdfExists(const std::filesystem::path& scanDir, const std::string& manga, const std::string& chapter);`
- `bool copyTree(TaskContext& ctx, const std::filesystem::path& src,`

## Dépendances et liens

Implémentation : `src/core/storage.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
