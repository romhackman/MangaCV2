---
name: mangacv2-cli
description: Comprehensive operational guide for running mangacv2-cli to resolve domains, build sitemap indexes, search manga online or locally, select titles and chapters, calculate page counts, download chapters/PDFs, clean cached data, and check for CLI updates.
---

# mangacv2-cli Skill Guide

## 1. Overview & Execution Model

`mangacv2-cli` is a command-line tool for searching manga titles, inspecting and selecting chapters, calculating image/page counts, running download and PDF/copy pipelines, and managing local cache/index files.

### Working Directory & Path Resolution Rules
1. **Executable Directory Shift (`cd` to binary folder)**: At startup, after checking `-h` / `--help` and `-v` / `--version`, the CLI records the caller's original launch directory and then changes the current working directory (`cwd`) to the directory containing the `mangacv2-cli` executable.
2. **State & Data Location (`data/` relative to executable)**: All internal state and data files (`data/domaine.json`, `data/last_search.json`, `data/selected_manga.json`, `data/last_chapters.json`, `data/heritage.json`, and any local search index) are read and written relative to the **executable's directory** (`data/...`).
3. **Download Output Directory (`-dc` / `-dc -o <path>`)**:
   - Without `-o`, the default destination is the **original launch directory** from which the user invoked `mangacv2-cli` (not the executable directory).
   - With `-o <path>`, if `<path>` is relative, it is resolved relative to the **original launch directory**, then normalized/canonicalized.

### Precedence, Dispatch Order & Single-Action Behavior
- **Immediate Flags (`-h`, `--help`, `-v`, `--version`)**: Checked first in argument order (`1` to `argc - 1`). If encountered, `mangacv2-cli` prints help or version information and exits immediately with code `0` without running network/state workflows.
- **Primary Command Dispatch**: After initialization and `SIGINT` handler setup, `mangacv2-cli` scans `argv` in a strict sequence of passes and executes **only the first matched primary command** (`handled = true`):
  1. `-sitemap`
  2. `-f` (which may be followed by `-local` and the query)
  3. `-sl` (which selects a search result and automatically chains into chapter fetching/listing)
  4. `-clear`
  5. `-ch` (optional chapter selection specification)
  6. `update`
  7. `-dc` (optional `-o <path>`)
  8. **Fallback / Domain Mode** (when none of the above 7 commands appear): checks for `-d` and `-r`; if neither is present, prints the current working directory and help text, and exits with code `1`.

Because the main dispatcher stops at the first matched command in that order, you **cannot** combine two separate top-level actions like `-f` and `-dc` or `-sitemap` and `-f` in a single invocation expecting both to run. Each workflow step is a separate CLI invocation that persists state into `data/*.json` for subsequent commands.

### Signals & Exit Codes
- **Interruption (`SIGINT` / `Ctrl+C`)**: Sets an atomic interruption flag so long-running operations (domain resolution, search, sitemap indexing, chapter scraping, or download pipeline) can stop cleanly or report cancellation.
- **Exit Code `0`**: Success (including help/version display, clean data wipe, or user declining `[y/n]` confirmation during `-dc`).
- **Exit Code `1`**: Invalid/missing arguments, out-of-range indices or chapter numbers, invalid chapter ranges, missing or corrupt JSON state files, network/scraping/indexing/pipeline/update failures, or inability to locate the executable directory.

---

## 2. State & Data Files (`data/`)

`mangacv2-cli` uses JSON files in `data/` as persistent handoff state between commands:

| File Path | Produced / Updated By | Consumed By | Purpose & Contents |
| :--- | :--- | :--- | :--- |
| `data/domaine.json` | Domain resolver (`-r`) | `-d`, network/domain modules | Stores current domain configuration; preserved by `-clear`. |
| `data/last_search.json` | `-f <query>` and `-f -local <query>` (when results are non-empty) | `-sl <number>` | Stores `query`, `local_mode` (`true`/`false`), and numbered `results` (`index`, `identifier`, `url`). |
| `data/selected_manga.json` | `-sl <number>` | `-ch` (when called without an explicit URL) | Stores the chosen search entry (`index`, `identifier`, `url`). |
| `data/last_chapters.json` | `-ch` (and automatically via `-sl` -> chapter run) | `-dc` (`-dc -o <path>`) | Stores `source`, `identifier`, `title`, `base_image_url`, `chapter_count`, `total_images`, full `chapters` array (`index`, `name`, `images`, `selected`), and—when chapters are selected via `-ch`—`selected_chapters`, `selected_chapter_count`, and `selected_total_images`. |
| `data/heritage.json` | `-sitemap` | `-sitemap` (for post-build stats) | Stores the built sitemap index (`scan` object mapping manga entries to scan lists) used to compute indexed manga and scan counts. |

---

## 3. Complete Command & Flag Reference

### Help & Version Flags

#### `-h` / `--help`
- **What it does**: Prints command usage and option summary to standard output and exits with code `0`.
- **How it works**: Evaluated before working-directory switching and before any state or network operations. If `-h` or `--help` appears anywhere in the arguments, help is printed and the process exits `0`.

#### `-v` / `--version`
- **What it does**: Prints `mangacv2-cli <CLI_VERSION>` and exits with code `0`.
- **How it works**: Evaluated alongside help flags before working-directory switching and before any state or network operations.

---

### Domain Commands

#### `-r`
- **What it does**: Resolves the current active domain/extension, updates domain configuration, prints progress logs, and outputs the resolved extension and base URL (`[OK] Extension : <ext> (<base_url>)`).
- **How it works**: Runs asynchronously in a background task while polling log lines and checking for `SIGINT` cancellation. Exits `0` on success, `1` on failure or cancellation.

#### `-d`
- **What it does**: Prints the raw contents of `data/domaine.json` to standard output.
- **How it works**: Opens `data/domaine.json` in binary mode and streams it to `stdout`. Fails with exit code `1` if the file cannot be opened or read.
- **Important nuance with `-r`**: In the fallback parser, `-d` is checked before `-r`. If both `-d` and `-r` are passed together without any higher-priority command, `-d` prints `data/domaine.json` and exits without running `-r`.

---

### Sitemap Indexing Command

#### `-sitemap`
- **What it does**: Builds the sitemap index database, writes/updates `data/heritage.json`, and prints statistics showing total indexed **mangas** and indexed **scans**.
- **How it works**: Executes the sitemap index builder with logging, progress, and `SIGINT` support. After indexing succeeds, it reads `data/heritage.json`, counts keys under `scan` as indexed mangas and sums array sizes across those entries as indexed scans, then prints the statistics block. Exits `1` if indexing fails or `data/heritage.json` cannot be read/parsed.

---

### Search & Selection Commands

#### `-f <name>`
- **What it does**: Searches online for manga matching `<name>`, prints numbered matches (`[1]`, `[2]`, ...) with identifier and URL, shows a hint to use `-sl <number>`, and saves non-empty results to `data/last_search.json` with `local_mode: false`.
- **How it works**: Joins all arguments after `-f` with spaces to form the search query. If no query text is provided, prints an error and exits `1`. Runs online title search; if `results` is non-empty, writes `data/last_search.json`. (If zero results are returned, it prints `0 resultat(s)` and does not overwrite `data/last_search.json`.)

#### `-f -local <name>`
- **What it does**: Searches the local index for manga matching `<name>`, prints numbered local matches, shows the `-sl <number>` hint, and saves non-empty results to `data/last_search.json` with `local_mode: true`.
- **How it works**: Detects `-local` immediately after `-f`, joins all subsequent arguments with spaces as `<name>`, fails with exit code `1` if `<name>` is empty or the local index cannot be loaded, and queries the local index.

#### `-sl <number>`
- **What it does**: Selects result number `<number>` (1-based) from `data/last_search.json`, saves it to `data/selected_manga.json`, and **automatically runs the chapter lookup** for that selected scan.
- **How it works**:
  1. Validates that `<number>` is present and is a positive integer (`>= 1`).
  2. Loads `data/last_search.json` and verifies `results` is a non-empty array and `<number> <= results.size()`.
  3. Writes `index`, `identifier`, and `url` to `data/selected_manga.json`.
  4. Immediately invokes the chapter workflow using the selected scan's URL (with no chapter filter), fetching chapters, printing the full summary, and writing `data/last_chapters.json`. If selection fails, the chapter step does not run and exit code `1` is returned.

---

### Chapter Inspection & Selection Commands

#### `-ch` (no selection argument)
- **What it does**: Fetches chapter information for the currently selected manga in `data/selected_manga.json`, prints the complete summary (total chapters and total images), and writes `data/last_chapters.json`.
- **How it works**: Reads `url` and `identifier` from `data/selected_manga.json` (failing with exit code `1` if missing, unreadable, or corrupt). Fetches chapter metadata via the scraper, sums all chapter image counts, prints the full summary and examples of `-ch` selection syntax, and saves `data/last_chapters.json` with `chapter_count` and `total_images`.

#### `-ch "<selection>"` / `-ch <selection>`
- **What it does**: Fetches chapters for the selected manga, filters/selects the specified chapters, prints each selected chapter (`#<index> | <name> -> <images> images`), displays selected vs. total chapters and selected vs. total images, prints `-dc` / `-dc -o <path>` hints, and saves the selection to `data/last_chapters.json`.
- **How it works**:
  - If multiple tokens follow `-ch` on the command line (for example, unquoted space-separated tokens), the top-level dispatcher concatenates them with commas before passing the selection string to the chapter parser.
  - Inside the selection parser, whitespace is normalized into commas, and tokens are split on `,`.
  - Each non-empty token is either:
    - A **single positive integer** (`1`, `5`, `9`): selects that 1-based chapter index (`1` to `totalChapters`).
    - A **caret range** (`<start>^<end>`, such as `15^25`): selects every chapter from `<start>` through `<end>` inclusive. Both endpoints must be positive integers with `start <= end` and `end <= totalChapters`.
  - Any non-positive number (`0`, negative numbers), non-numeric text, inverted range (`20^10`), or index exceeding `totalChapters` causes an error and exit code `1` (without writing `data/last_chapters.json`).
  - When valid, `data/last_chapters.json` includes `selected_chapters`, `selected_chapter_count`, and `selected_total_images`, and marks matching entries with `"selected": true` in `chapters`.

---

### Download Command

#### `-dc`
- **What it does**: Reads `data/last_chapters.json`, displays a download summary (`Nom`, `Chapitres`, `Pages`, `Destination`), prompts interactively for confirmation (`[y/n]`), runs the download/PDF/copy pipeline upon confirmation, and prints the final outcome (`PDF crees`, `Copies`, and optional `Manquants`).
- **How it works**:
  1. Determines destination directory: defaults to the original launch directory.
  2. Loads `data/last_chapters.json`; fails with exit code `1` if missing, corrupt, or containing no usable chapters.
  3. Determines target chapters and target pages:
     - Uses `selected_chapters` if present and non-empty; otherwise uses chapters whose `"selected"` flag is `true`; if no chapter has `"selected": true` and no explicit `selected_chapters` array exists, defaults to all chapters.
     - Displays `(selection)` if a subset of chapters is targeted, or `(tous)` if all chapters are targeted.
  4. Prompts on `stdin`: `Confirmer le telechargement ? [y/n] : `. Accepts `y`, `yes`, `o`, `oui` (case-insensitive, trimmed) to proceed, or `n`, `no`, `non` to cancel cleanly with exit code `0`. Any other input re-prompts.
  5. During execution, displays a live console progress bar tracking `Preparation`, `Telechargement`, `Creation PDF`, and `Copie` phases until completion.
  6. Prints `PDF crees`, `Copies`, and `Manquants` (if any). Returns exit code `0` on success or `1` on failure/interruption.

#### `-dc -o <path>`
- **What it does**: Same as `-dc`, but writes output to `<path>` instead of the launch directory, labeling the summary destination with `(option -o)`.
- **How it works**: Scans arguments after `-dc` for `-o`. If `-o` is present without a following non-empty path argument, prints an error and exits `1`. Resolves relative `<path>` against the original launch directory and normalizes/canonicalizes it before prompting for confirmation and running the pipeline.

---

### Storage Maintenance & Update Commands

#### `-clear`
- **What it does**: Deletes contents inside the `data/` directory while preserving `data/domaine.json` (matched case-insensitively as `domaine.json`).
- **How it works**: Checks if `data` exists. If `data` does not exist, prints an info message and exits `0`. If `data` exists but is not a directory, exits `1`. Iterates through entries in `data`: skips regular file `domaine.json` (case-insensitive) and removes all other files/subdirectories recursively. Reports how many items were removed and whether `data/domaine.json` was kept or absent. Exits `0` if no removal errors occurred, or `1` if one or more deletions failed.

#### `update`
- **What it does**: Checks GitHub releases for a newer CLI archive matching the current OS platform (`mangacv2-cli_win_v...` on Windows or `mangacv2-cli_linux_v...` on Linux), compares versions (ignoring leading `v`/`V`), and prints either an up-to-date message or update details plus `gh release download` and `curl -L` commands.
- **How it works**: Queries the latest release metadata, finds the first asset matching the platform prefix and strips known archive extensions (`.tar.gz`, `.tar.xz`, `.tar.zst`, `.tgz`, `.7z`, `.zip`). Compares normalized version strings against the built-in CLI version and prints instructions if a different version is found. Exits `0` on check completion, or `1` if the release check fails or no matching platform asset exists.

---

## 4. All Command & Argument Combinations

### Standalone & Informational Combinations
- `mangacv2-cli` (no arguments): Prints working directory and help text; exits with code `1`.
- `mangacv2-cli -h` or `mangacv2-cli --help`: Prints help text; exits with code `0`.
- `mangacv2-cli -v` or `mangacv2-cli --version`: Prints CLI version; exits with code `0`.
- `mangacv2-cli -r`: Resolves domain and updates configuration.
- `mangacv2-cli -d`: Prints `data/domaine.json`.
- `mangacv2-cli -sitemap`: Builds sitemap index (`data/heritage.json`) and prints manga/scan counts.
- `mangacv2-cli -clear`: Clears `data/` except `data/domaine.json`.
- `mangacv2-cli update`: Checks for CLI release updates for the current OS and shows download commands if different.

### Search, Selection, Chapter & Download Combinations
- `mangacv2-cli -f <single_word_title>`: Online search for a single-word title.
- `mangacv2-cli -f <multi word title>`: Online search for a multi-word title (words joined with spaces).
- `mangacv2-cli -f -local <single_word_title>`: Local index search for a single-word title.
- `mangacv2-cli -f -local <multi word title>`: Local index search for a multi-word title.
- `mangacv2-cli -sl <n>` (e.g., `-sl 1`): Selects result `n` from `data/last_search.json`, saves `data/selected_manga.json`, and fetches/lists all chapters into `data/last_chapters.json`.
- `mangacv2-cli -ch`: Fetches and summarizes all chapters and total images for `data/selected_manga.json`, saving `data/last_chapters.json`.
- `mangacv2-cli -ch <single_chapter>` (e.g., `-ch 1`): Selects chapter `1`, calculates its images, prints selected chapters, and updates `data/last_chapters.json`.
- `mangacv2-cli -ch "<comma_list>"` (e.g., `-ch "1, 5, 9"` or `-ch "1,5,9"`): Selects specific chapters, calculates total selected images, and updates `data/last_chapters.json`.
- `mangacv2-cli -ch <start>^<end>` (e.g., `-ch 15^25`): Selects inclusive chapter range from `<start>` to `<end>`, calculates images, and updates `data/last_chapters.json`.
- `mangacv2-cli -ch "<mixed_list_and_ranges>"` (e.g., `-ch "1, 5, 15^25"` or `-ch "1^3, 7, 10^12"`): Combines individual chapters and caret ranges, deduplicates them in ascending order, calculates total images, and updates `data/last_chapters.json`.
- `mangacv2-cli -dc`: Prompts `[y/n]` and downloads target chapters from `data/last_chapters.json` into the original launch directory.
- `mangacv2-cli -dc -o <destination_dir>`: Prompts `[y/n]` and downloads target chapters from `data/last_chapters.json` into `<destination_dir>` (resolved from the original launch directory if relative).

---

## 5. End-to-End Workflows for AI Agents

### Workflow A: Standard Online Search -> Select -> Filter Chapters -> Download to Custom Folder
1. `mangacv2-cli -f One Piece`
2. Inspect output indices, then run `mangacv2-cli -sl 1` (selects item 1 and populates `data/last_chapters.json`).
3. Narrow down chapters and check image count: `mangacv2-cli -ch "1, 2, 10^12"`.
4. Run `mangacv2-cli -dc -o ./output_manga` and answer `y` when prompted for confirmation (note: `-dc` requires interactive `y`/`n` input on `stdin`).

### Workflow B: Offline / Local Index Search -> Download All Chapters to Launch Directory
1. Optionally ensure index/domain state is ready (`mangacv2-cli -sitemap` or `mangacv2-cli -r`).
2. `mangacv2-cli -f -local Naruto`
3. `mangacv2-cli -sl 2`
4. `mangacv2-cli -dc` and confirm with `y`.

### Workflow C: Re-checking or Changing Chapter Selection Without Re-searching
- If `data/selected_manga.json` already exists, you can run `mangacv2-cli -ch` to view all chapters again, or `mangacv2-cli -ch "5^10"` to change the selected chapters saved in `data/last_chapters.json` before running `-dc`.

### Workflow D: Cache Cleanup & Domain Check
- Inspect domain config: `mangacv2-cli -d`
- Refresh domain: `mangacv2-cli -r`
- Wipe temporary search/chapter/index cache while keeping `data/domaine.json`: `mangacv2-cli -clear`

---

## 6. Operational Pitfalls & Edge Cases to Handle

1. **Interactive Confirmation Blocker on `-dc`**: `-dc` and `-dc -o <path>` always print a summary and block waiting for `y`/`yes`/`o`/`oui` or `n`/`no`/`non` on `stdin` before starting the download pipeline. If run non-interactively without providing an answer on `stdin`, it will wait or fail to read confirmation.
2. **Relative Paths Depend on Where the CLI Was Launched**: Because `mangacv2-cli` switches its working directory to the executable's folder at runtime, `-dc -o <relative_path>` resolves `<relative_path>` against the **original launch directory**, whereas `data/` files live under the **executable directory**. Always pass explicit paths carefully and verify the launch directory when using relative `-o` paths.
3. **Zero Search Results Do Not Overwrite `data/last_search.json`**: `-f` and `-f -local` only save `data/last_search.json` when `results` is non-empty. Running `-sl <n>` afterward will still read whatever previous search was stored in `data/last_search.json` unless no file exists yet.
4. **Strict Selection Validation in `-ch`**: Chapter numbers and range bounds are 1-based, must be positive integers (`0` is rejected), must satisfy `start <= end` for `^` ranges, and cannot exceed the total number of chapters in the manga. Any invalid token fails the entire `-ch` command with exit code `1`.
5. **Only One Primary Command Runs Per Invocation**: Passing multiple action flags in one command (such as `-f Naruto -dc` or `-r -f Naruto`) will only execute the first matching command in the dispatcher's priority order. Chain separate commands sequentially instead.