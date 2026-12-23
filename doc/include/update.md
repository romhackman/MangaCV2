# `include/update.h` — update

## Rôle

Structures `ReleaseAsset`/`ReleaseInfo` et fonction de récupération de la dernière release GitHub.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `struct ReleaseAsset {`
- `struct ReleaseInfo {`
- `namespace Update {`
- `bool GetLatestRelease(ReleaseInfo& release);`

## Dépendances et liens

Implémentation : `src/core/update.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
