# `include/platform.h` — platform

## Rôle

Fonctions spécifiques à la plateforme Windows : encodage, console, chemins, boîte de dialogue et ouverture de fichiers.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace platform`
- `namespace fs = std::filesystem;`
- `std::wstring toWide(const std::string& s);`
- `std::string  toUtf8(const std::wstring& w);`
- `fs::path     pathFromUtf8(const std::string& s);`
- `std::string  pathToUtf8(const fs::path& p);`
- `fs::path exeDir();`
- `void     enterExeDir();            // SetCurrentDirectory(dossier de l'exe)`
- `void attachParentConsole();`
- `bool consoleActive();`
- `void consoleWrite(const std::string& line);`
- `std::string defaultDestination();            // Documents\Manga`
- `std::string browseForFolder();               // boite de dialogue, "" si annule`
- `void        openFolder(const fs::path& p);   // Explorateur`
- `void        openInBrowser(const fs::path& file); // navigateur par defaut`
- `void showError(const std::string& title, const std::string& message);`

## Dépendances et liens

Implémentation : `src/core/platform.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
