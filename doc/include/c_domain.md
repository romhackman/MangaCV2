# `include/c_domain.h` — c_domain

## Rôle

Interface CLI de lecture et résolution du domaine (`domaine_cli`).

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace domaine_cli`
- `struct Options`
- `Options parseArgs(int argc, char* argv[]);`
- `bool printDomainJson(const std::string& relativePath = "data/domaine.json");`
- `int runResolve(const std::atomic<bool>& interrupted);`

## Dépendances et liens

Implémentation : `src/cli/c_domain.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
