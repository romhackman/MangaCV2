# `include/nanosvgrast.h` — nanosvgrast

## Rôle

Rasteriseur NanoSVG intégré : conversion des formes SVG en pixels RGBA.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `image = nsvgParseFromFile("test.svg", "px", 96);`
- `struct NSVGrasterizer* rast = nsvgCreateRasterizer();`
- `unsigned char* img = malloc(w*h*4);`
- `nsvgRasterize(rast, image, 0,0,1, img, w, h, w*4);`
- `NSVGrasterizer* nsvgCreateRasterizer(void);`
- `void nsvgRasterize(NSVGrasterizer* r,`
- `void nsvgDeleteRasterizer(NSVGrasterizer*);`
- `struct NSVGedge* next;`
- `struct NSVGactiveEdge *next;`
- `struct NSVGmemPage* next;`
- `struct NSVGrasterizer`
- `NSVGrasterizer* nsvgCreateRasterizer(void)`
- `NSVGrasterizer* r = (NSVGrasterizer*)malloc(sizeof(NSVGrasterizer));`
- `if (r == NULL) goto error;`
- `memset(r, 0, sizeof(NSVGrasterizer));`
- `nsvgDeleteRasterizer(r);`
- `void nsvgDeleteRasterizer(NSVGrasterizer* r)`
- `if (r == NULL) return;`
- `while (p != NULL) {`
- `free(p);`
- `if (r->edges) free(r->edges);`
- `if (r->points) free(r->points);`
- `if (r->points2) free(r->points2);`
- `if (r->scanline) free(r->scanline);`
- `free(r);`
- `if (cur != NULL && cur->next != NULL) {`
- `newp = (NSVGmemPage*)malloc(sizeof(NSVGmemPage));`
- `if (newp == NULL) return NULL;`
- `memset(newp, 0, sizeof(NSVGmemPage));`
- `if (cur != NULL)`
- `while (p != NULL) {`
- `if (size > NSVG__MEMPAGE_SIZE) return NULL;`
- `if (r->curpage == NULL || r->curpage->size+size > NSVG__MEMPAGE_SIZE) {`
- `r->curpage = nsvg__nextPage(r, r->curpage);`
- `if (r->npoints > 0) {`
- `if (nsvg__ptEquals(pt->x,pt->y, x,y, r->distTol)) {`
- `pt->flags = (unsigned char)(pt->flags | flags);`
- `if (r->npoints+1 > r->cpoints) {`
- `r->points = (NSVGpoint*)realloc(r->points, sizeof(NSVGpoint) * r->cpoints);`
- `if (r->points == NULL) return;`
- `pt->flags = (unsigned char)flags;`
- `if (r->npoints+1 > r->cpoints) {`
- `r->points = (NSVGpoint*)realloc(r->points, sizeof(NSVGpoint) * r->cpoints);`
- `if (r->points == NULL) return;`
- `if (r->npoints > r->cpoints2) {`

## Dépendances et liens

Bibliothèque intégrée dans cet en-tête ; aucun `.cpp` du projet ne lui correspond.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
