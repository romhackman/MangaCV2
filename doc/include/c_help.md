# `include/c_help.h` — c_help

## Rôle

Détection des options d’aide et impression du manuel CLI (`cli`).

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace cli`
- `bool isHelpFlag(const char* arg);`
- `void printHelp(const char* progName);`

## Dépendances et liens

Implémentation : `src/cli/c_help.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
