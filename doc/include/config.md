# `include/config.h` — config

## Rôle

Constantes globales de fenêtre, versions, chemins de données, URL de base et palette de couleurs.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `namespace cfg`
- `namespace color`

## Dépendances et liens

En-tête de constantes/types partagés ; pas de fichier `.cpp` dédié.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
