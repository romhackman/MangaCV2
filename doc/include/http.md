# `include/http.h` — http

## Rôle

API HTTP commune et utilitaires réseau/URL basés sur libcurl.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace http`
- `namespace fs = std::filesystem;`
- `struct Request`
- `struct Response`
- `void globalInit();`
- `void globalCleanup();`
- `const char* browserUserAgent();`
- `std::string urlEncode(const std::string& text);`
- `class Session`
- `Session();`
- `~Session();`
- `Session(const Session&) = delete;`
- `Session& operator=(const Session&) = delete;`
- `Response get(const Request& request, const std::atomic<bool>* cancel = nullptr);`
- `Response download(const std::string& url, const fs::path& output,`

## Dépendances et liens

Implémentation : `src/core/http.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
