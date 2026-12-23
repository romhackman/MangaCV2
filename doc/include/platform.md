# `include/platform.h` — platform

## Rôle

Couche d’abstraction des opérations dépendantes du système. Elle fournit les conversions UTF-8, la résolution du dossier de l’exécutable, la gestion de la console, la destination par défaut, l’ouverture de dossiers/fichiers et l’affichage d’erreurs. L’implémentation contient des branches Windows et Linux ; elle est utilisée notamment par la CLI multiplateforme. Certaines fonctions d’interface (comme la sélection de dossier) peuvent être indisponibles selon la plateforme.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace platform`
- `namespace fs = std::filesystem;`
- `std::wstring toWide(const std::string& s);`
- `std::string  toUtf8(const std::wstring& w);`
- `fs::path     pathFromUtf8(const std::string& s);`
- `std::string  pathToUtf8(const fs::path& p);`
- `fs::path exeDir();`
- `void     enterExeDir();            // Place le répertoire courant dans le dossier de l’exécutable`
- `void attachParentConsole();`
- `bool consoleActive();`
- `void consoleWrite(const std::string& line);`
- `std::string defaultDestination();               // Documents/Manga ou ~/Documents/Manga`
- `std::string browseForFolder();                  // boîte de dialogue, "" si indisponible/annulée`
- `void        openFolder(const fs::path& p);      // Explorateur / gestionnaire de fichiers`
- `void        openInBrowser(const fs::path& file); // navigateur par défaut`
- `void showError(const std::string& title, const std::string& message);`

## Dépendances et liens

Implémentation : `src/core/platform.cpp`. Les branches Windows s’appuient sur les API Win32 ; les branches Linux utilisent notamment `/proc/self/exe`, les appels POSIX et les outils système disponibles.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- La CLI utilise cette couche pour rester indépendante des API Win32 lorsqu’elle fonctionne sous Linux.
- La présence de fonctions de plateforme ne rend pas la GUI multiplateforme : son point d’entrée reste Windows.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
