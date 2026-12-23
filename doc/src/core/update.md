# `src/core/update.cpp` — Récupération de la dernière release GitHub

## Responsabilité

Implémente la récupération des informations de la dernière release publiée sur GitHub pour le dépôt `romhackman/MangaCV2`. Effectue une requête HTTP vers l'API GitHub, récupère la réponse JSON et extrait les informations de version ainsi que les fichiers téléchargeables associés.

## Interfaces et fonctionnement

Implémente `Update::GetLatestRelease(ReleaseInfo& release)`, déclarée dans `include/update.h`.

La fonction initialise une session libcurl, configure l'URL de l'API GitHub, le callback de réception, le User-Agent `MangaCV2-Updater`, le suivi des redirections et un délai maximal de 15 secondes.

La réponse HTTP est stockée dans une chaîne de caractères grâce à `WriteCallback()`, fonction interne qui ajoute les données reçues au tampon.

Après l'exécution de la requête, le code HTTP est vérifié. Si la requête échoue ou si le serveur ne retourne pas le code 200, la fonction retourne `false`.

En cas de succès, la réponse est analysée avec `nlohmann/json` afin de renseigner les champs de `ReleaseInfo` et de parcourir le tableau `assets` pour construire les objets `ReleaseAsset`.

## Relations avec le reste du projet

Déclaré dans `include/update.h`. Utilise libcurl pour les communications HTTP et `nlohmann/json` pour le traitement des données JSON.

Interroge directement l'API GitHub du dépôt `romhackman/MangaCV2`. Les résultats peuvent ensuite être utilisés par les autres modules du projet pour afficher les informations de mise à jour et accéder aux fichiers de la release.

## Points à retenir

- Ce fichier centralise la communication avec l'API GitHub Releases.
- `WriteCallback()` est une fonction interne utilisée par libcurl pour accumuler la réponse HTTP.
- Les champs `tag_name`, `name`, `published_at` et `html_url` alimentent les informations générales de `ReleaseInfo`.
- Chaque élément du tableau `assets` est converti en `ReleaseAsset` à partir de `name`, `size` et `browser_download_url`.
- La liste `release.assets` est vidée avant d'être reconstruite à partir de la réponse reçue.
- La session CURL est libérée avec `curl_easy_cleanup()` après la requête.
- Les erreurs de requête, les codes HTTP inattendus et les erreurs d'analyse JSON entraînent un retour `false`.
- Le traitement JSON est protégé par un bloc `try/catch` qui intercepte toutes les exceptions.
- Ce fichier ne télécharge pas les fichiers de la release : il récupère uniquement leurs métadonnées et leurs URL de téléchargement.