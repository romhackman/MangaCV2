# `include/utils.h` — utils

## Rôle

Fonctions utilitaires de chaînes, encodage, tri et extraction HTML.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace utils`
- `std::string trim(std::string v);`
- `std::string toLower(std::string v);`
- `void        eraseLastChar(std::string& s);      // respecte l'UTF-8`
- `std::string formatBytes(std::uintmax_t bytes);`
- `std::string sanitizeName(std::string name, const std::string& fallback);`
- `bool naturalLess(const std::string& a, const std::string& b);`
- `std::string percentEncode(const std::string& s);`
- `std::string decodeHtml(std::string value);`
- `std::string stripTags(const std::string& value);                 // sans balises, decode, trim`
- `std::string attrValue(const std::string& tag, const std::string& attr);`
- `bool        hasClass(const std::string& classAttr, const std::string& token);`
- `std::string extractBetween(const std::string& text, const std::string& startToken,`

## Dépendances et liens

Implémentation : `src/core/utils.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
