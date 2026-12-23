# `include/c_search.h` — c_search

## Rôle

Interface CLI de recherche et sélection d’un résultat (`search_cli`).

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace search_cli`
- `int run(int argc, char* argv[], int flagIndex, std::atomic<bool>& interrupted);`
- `int selectResult(int argc, char* argv[], int flagIndex);`

## Dépendances et liens

Implémentation : `src/cli/c_search.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
