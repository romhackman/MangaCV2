# `include/app.h` — app

## Rôle

État global de l’application, énumération des écrans et méthodes de navigation, de recherche, de scraping, de téléchargement et de rafraîchissement.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `enum class Screen { Home, Settings, Prepare, Search, Scraping, Chapters, Download, Done, Error };`
- `struct App`
- `std::string info;                            // petit message vert (accueil / parametres)`
- `bool useDirectSearch = true;                 // false = base locale (sitemap)`
- `void goHome(const std::string& message = "");`
- `void goSettings();`
- `void leaveSettings();`
- `void fail(const std::string& message);`
- `void stopAll();`
- `void refreshIndex();`
- `void refreshCache();`
- `void refreshLibrary();`
- `void selectFolder(const std::string& name);`
- `void startSearchFlow();`
- `void enterSearch();`
- `void startPrepare(bool thenSearch);`
- `void updateIndex();`
- `void doSearch();`
- `void cancelSearch();`
- `void chooseResult(const SearchResult& r);`
- `void startScrape(const SearchResult& r);`
- `void startDownload();`
- `void cancelDownload();`
- `void openDestination();`
- `void clearCacheOrConfirm();`
- `int selectedCount() const;`
- `void update();                               // appele a chaque image`
- `void onWheel(int mx, int my, int dy);`
- `void onPrepareDone();`
- `void onSearchDone();`
- `void onScrapeDone();`
- `void onDownloadDone();`

## Dépendances et liens

Implémentation : `src/app/app.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
