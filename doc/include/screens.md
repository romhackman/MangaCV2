# `include/screens.h` — screens

## Rôle

API de rendu et de gestion des clics des écrans GUI.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace screens`
- `void render(App& app, int mx, int my, Uint32 ticks);`
- `void click(App& app, int x, int y, bool& running);`
- `void header(const std::string& subtitle);`
- `void renderHome(App& app, int mx, int my, Uint32 ticks);`
- `void clickHome(App& app, int x, int y);`
- `void renderSettings(App& app, int mx, int my, Uint32 ticks);`
- `void clickSettings(App& app, int x, int y);`
- `void renderSearch(App& app, int mx, int my, Uint32 ticks);`
- `void clickSearch(App& app, int x, int y);`
- `void renderChapters(App& app, int mx, int my, Uint32 ticks);`
- `void clickChapters(App& app, int x, int y);`
- `void renderPrepare(App& app, int mx, int my, Uint32 ticks);`
- `void renderScraping(App& app, int mx, int my, Uint32 ticks);`
- `void renderDownload(App& app, int mx, int my, Uint32 ticks);`
- `void renderDone(App& app, int mx, int my, Uint32 ticks);`
- `void renderError(App& app, int mx, int my, Uint32 ticks);`
- `void clickProgress(App& app, int x, int y);   // Prepare, Scraping, Download, Done, Error`

## Dépendances et liens

Implémentation : `src/app/screens.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
