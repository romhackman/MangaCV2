# `include/gfx.h` — gfx

## Rôle

API de rendu SDL2 des contrôles, textes, formes, SVG, progression et journaux.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace gfx`
- `bool init(SDL_Window* window, std::string& error);`
- `void shutdown();`
- `void beginFrame();`
- `void endFrame();`
- `void setColor(SDL_Color c);`
- `void fillRect(const SDL_Rect& r, SDL_Color c);`
- `void strokeRect(const SDL_Rect& r, SDL_Color c);`
- `void clip(const SDL_Rect* r);                 // nullptr = pas de clip`
- `void text(const std::string& s, int x, int y, SDL_Color c, bool big = false);`
- `int  textWidth(const std::string& s);`
- `int  lineHeight();`
- `std::string fitHead(std::string s, int maxW);   // "Un titre tr..."`
- `std::string fitTail(std::string s, int maxW);   // "...dossier\fichier"`
- `bool inRect(int x, int y, const SDL_Rect& r);`
- `void button(const SDL_Rect& r, const std::string& label, int mx, int my,`
- `void checkbox(const SDL_Rect& r, bool checked);`
- `void radio(const SDL_Rect& r, const std::string& label, bool selected);`
- `void progress(const SDL_Rect& r, double fraction, SDL_Color fill, Uint32 ticks);   // < 0 = indetermine`
- `void logBox(const std::vector<std::string>& lines, int x, int y, int w, int rows);`
- `void scrollbar(const SDL_Rect& area, int contentH, int offset);`
- `int  clampScroll(int offset, int contentH, int viewH);`
- `void drawSvg(const std::string& path, const SDL_Rect& rect);`
- `void drawSvgRotated(`

## Dépendances et liens

Implémentation : `src/app/gfx.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
