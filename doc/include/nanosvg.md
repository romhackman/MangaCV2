# `include/nanosvg.h` — nanosvg

## Rôle

Bibliothèque tierce NanoSVG intégrée : analyse de fichiers/contenus SVG en structures de formes.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `image = nsvgParseFromFile("test.svg", "px", 96);`
- `printf("size: %f x %f\n", image->width, image->height);`
- `for (NSVGshape *shape = image->shapes; shape != NULL; shape = shape->next) {`
- `for (NSVGpath *path = shape->paths; path != NULL; path = path->next) {`
- `for (int i = 0; i < path->npts-1; i += 3) {`
- `drawCubicBez(p[0],p[1], p[2],p[3], p[4],p[5], p[6],p[7]);`
- `nsvgDelete(image);`
- `struct NSVGpath* next;		// Pointer to next path, or NULL if last element.`
- `float strokeWidth;			// Stroke width (scaled).`
- `float strokeDashOffset;		// Stroke dash offset (scaled).`
- `float strokeDashArray[8];	// Stroke dash array (scaled).`
- `unsigned char paintOrder;	// Encoded paint order (3×2-bit fields) see NSVGpaintOrder`
- `struct NSVGshape* next;		// Pointer to next shape, or NULL if last element.`
- `NSVGimage* nsvgParseFromFile(const char* filename, const char* units, float dpi);`
- `NSVGimage* nsvgParse(char* input, const char* units, float dpi);`
- `NSVGpath* nsvgDuplicatePath(NSVGpath* p);`
- `void nsvgDelete(NSVGimage* image);`
- `return strchr(" \t\n\v\f\r", c) != 0;`
- `void (*contentCb)(void* ud, const char* s),`
- `while (*s && nsvg__isspace(*s)) s++;`
- `if (!*s) return;`
- `if (contentCb)`
- `(*contentCb)(ud, s);`
- `void (*startelCb)(void* ud, const char* el, const char** attr),`
- `void (*endelCb)(void* ud, const char* el),`
- `while (*s && nsvg__isspace(*s)) s++;`
- `if (*s == '/') {`
- `if (!*s || *s == '?' || *s == '!')`
- `while (*s && !nsvg__isspace(*s)) s++;`
- `if (*s) { *s++ = '\0'; }`
- `while (!end && *s && nattr < NSVG_XML_MAX_ATTRIBS-3) {`
- `while (*s && nsvg__isspace(*s)) s++;`
- `if (!*s) break;`
- `if (*s == '/') {`
- `while (*s && !nsvg__isspace(*s) && *s != '=') s++;`
- `if (*s) { *s++ = '\0'; }`
- `while (*s && *s != '\"' && *s != '\'') s++;`
- `if (!*s) break;`
- `while (*s && *s != quote) s++;`
- `if (*s) { *s++ = '\0'; }`
- `if (name && value) {`
- `if (start && startelCb)`
- `(*startelCb)(ud, name, attr);`
- `if (end && endelCb)`
- `(*endelCb)(ud, name);`

## Dépendances et liens

Bibliothèque intégrée dans cet en-tête ; aucun `.cpp` du projet ne lui correspond.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
