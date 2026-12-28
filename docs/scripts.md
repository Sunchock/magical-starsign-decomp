# Guide des scripts Python (`scripts/`)

Ce document décrit l'ensemble des scripts d'automatisation du dépôt : build *matching*, synchronisation des symboles et extraction des assets.

---

## 1. `scripts/build.py` — Build & vérification *matching*

Orchestre toute la chaîne de compilation, d'édition de liens et de contrôle binaire pour les **16 modules** (`arm9`, `itcm`, `dtcm` et `ov000` à `ov012`).

### Étapes exécutées (build complet)
1. **`dsd delink`** : découpe les binaires extraits en fichiers objets relogeables (`build/delinks/**/*.o`) selon `config/arm9/config.yaml` et `delinks.txt` (ignoré automatiquement quand `config/` n'a pas changé, sauf `--rebuild`).
2. **`dsd lcf`** : génère `build/arm9.lcf` et `build/objects.txt`. Pour chaque unité déclarée `complete` dans `delinks.txt`, `dsd` substitue automatiquement l'objet compilé (`build/src/**/*.o`) à l'objet délinké.
3. **Compilation C/C++ (`mwccarm 1.2/sp4`)** : compile en parallèle (`-j`/`--jobs`) et de manière incrémentale les fichiers `src/**/*.{c,cpp}` vers `build/src/**/*.o` en suivant les `#include "..."` transitifs réels de chaque source (plus `.flags.stamp` sur `MWCC_FLAGS`). Seuls les `.c`/`.cpp` impactés par une modification de header sont recompilés.
   - Flags utilisés : `-proc arm946e -O4,p -interworking -enum int -char signed -inline on,noauto -Cpp_exceptions off -RTTI off -nostdinc -Iinclude`.
4. **Édition de liens (`mwldarm 1.2/sp4`)** : assemble tous les objets dans `build/arm9.nef` et génère les 16 binaires dans `build/build/`.
5. **Vérification octet par octet (`dsd check modules --fail`)** : compare l'empreinte de chacun des 16 modules à l'original et échoue au moindre octet différent.
6. **Configuration `objdiff` (`dsd objdiff`)** : met à jour `build/objdiff.json`.

### Sortie, verrou et mode rapide
- **Sortie silencieuse** : les commandes et les logs `[INFO]` des outils ne sont affichés qu'en cas d'échec ou avec `-v`. Les avertissements du compilateur sont toujours affichés. La vérification se résume à une ligne `Module check: 16/16 OK`.
- **Verrou** : `build/.build.lock` sérialise les builds concurrents (sous-agents en parallèle). Un build qui trouve le verrou pris attend tout seul (`Waiting for build lock...`), sans relance manuelle.
- **Mode rapide** (`--no-check` avec `--diff` ou `-s`) : seule l'unité étudiée est compilée, sans édition de liens. `delink`/`lcf`/`objdiff` ne sont relancés que si un fichier de `config/` a changé depuis le dernier passage (`build/.config.stamp`). Une itération prend ~0,3 s au lieu de ~6–9 s, et une erreur de compilation dans le `.c` d'un autre sous-agent ne bloque plus le diff.

### Options CLI
```powershell
# Build standard + vérification 16/16
python scripts/build.py

# Forcer la recompilation complète de tous les fichiers src/
python scripts/build.py --rebuild

# Afficher le tableau d'avancement matching (unités et fonctions) via objdiff-cli
python scripts/build.py --report
python scripts/build.py --report-unit src/ov000/ --report-quiet

# Comparer une fonction précise (% de match + lignes d'écart, cible vs compilé)
python scripts/build.py --no-check --diff src/planet Planet_UpdateLightDarkCycle

# Taille et % de match de chaque fonction d'une unité (+ diffs des fns sous le seuil en 1 appel)
python scripts/build.py --no-check -s src/ov000/map_hdma_wave
python scripts/build.py --no-check --diff-below src/ov000/map_hdma_wave [--threshold 100] [--max-lines 25]
```

| Option | Description |
| :--- | :--- |
| `-r`, `--rebuild` | Force la recompilation de tous les fichiers `.c`/`.cpp` sous `src/`. |
| `--report` | Affiche un résumé par unité et par fonction via `objdiff-cli report generate` (et met à jour `build/report.json`). |
| `--report-unit PREFIX` | Filtre `--report` sur les unités `src/` correspondant à `PREFIX` (répétable, ex. `src/ov000/` ou `ov000`). |
| `--report-quiet` | Affiche uniquement l'en-tête global et 1 ligne par unité (sans le détail par fonction ; combinable avec `--report-unit`). |
| `-d UNIT SYMBOL`, `--diff UNIT SYMBOL` | Affiche le % de match puis les instructions en écart (type d'écart objdiff : `arg_mismatch`, `replace`, `insert`, `delete`…) entre l'objet délinké (cible `T`) et l'objet compilé (base `B`). |
| `--diff-below UNIT` | Affiche en 1 appel le résumé `-s` puis le diff de chaque fonction sous le seuil Phase 5 (95 %, ou 90 % si > 1 Ko ; surchargeable via `--threshold PCT`). |
| `--max-lines N` | Nombre maximal de lignes d'écart affichées par `--diff` / `--diff-below` (défaut : 40). |
| `-s UNIT`, `--unit-summary UNIT` | Une ligne `symbole taille %` par fonction de l'unité (remplace `--report` pendant l'itération). |
| `--no-check` | Ignore l'édition de liens et `dsd check modules --fail` ; avec `--diff`/`-s`, active le mode rapide. |
| `-j N`, `--jobs N` | Nombre de compilations C/C++ en parallèle (défaut : `min(CPU, 8)`). |
| `-v`, `--verbose` | Affiche chaque commande et la sortie complète des outils. |

---

## 2. `scripts/sync_symbols.py` — Gestion & synchro des symboles

Outil d'audit et de synchronisation entre Ghidra et les 16 fichiers `config/arm9/**/symbols.txt` (`main`, `itcm`, `dtcm`, `ov000`–`ov012`).

### Sous-commandes
```powershell
# Statistiques des symboles nommés par module (16 modules)
python scripts/sync_symbols.py stats

# Vérifier l'absence de doublons dans les 16 fichiers symbols.txt
python scripts/sync_symbols.py check

# Chercher un symbole par adresse (même au milieu d'une fonction) ou par regex de nom
python scripts/sync_symbols.py find 0x021ba1b0 -m ov000
python scripts/sync_symbols.py find "^MapHdma_" --limit 10

# Renommer un symbole dans un module par son adresse (+ références dans src/ et include/)
python scripts/sync_symbols.py rename main 0x02003b64 Planet_GetOrbitAngle [--update-sources] [--dry-run]

# Appliquer un lot de renommages depuis un fichier JSON {module: {0xaddr: name}} (+ sources + payload batch Ghidra)
python scripts/sync_symbols.py apply-json renames.json [--update-sources] [--ghidra-out build/ghidra_batch.json] [--dry-run]

# Générer uniquement le payload JSON batch pour Ghidra MCP (apply_documentation + rename_symbol)
python scripts/sync_symbols.py ghidra-batch renames.json [-o build/ghidra_batch.json]

# Exporter tous les symboles nommés vers un JSON (avec espace mémoire Ghidra)
python scripts/sync_symbols.py export-ghidra build/named_symbols.json

# Auditer les structs locales dupliquées, globales anonymes chaudes et fonctions non nommées
python scripts/sync_symbols.py audit [ov000] [--strict]
```

| Sous-commande | Rôle |
| :--- | :--- |
| `stats` | Affiche le nombre et le pourcentage de symboles/fonctions nommés pour chaque module. |
| `check` | Contrôle qu'aucun nom de symbole n'est dupliqué dans un même module (code retour non nul en cas d'erreur). |
| `find` | Recherche compacte (`module adresse taille type nom`) par adresse hexadécimale ou regex de nom (`-m MODULE`, `--limit N`). |
| `rename` | Renomme proprement un symbole à une adresse donnée en vérifiant l'absence de collision (`--update-sources` propage le nouveau nom en mot entier dans `src/` et `include/`, `--dry-run` disponible). |
| `apply-json` | Applique des renommages en lot sur plusieurs modules depuis un JSON (`--update-sources`, `--ghidra-out FILE` et `--dry-run` disponibles). |
| `ghidra-batch` | Génère depuis un JSON `{module: {0xaddr: name}}` le payload batch atomique GhidraMCP 7.3+ (`rename_function` + `rename_symbol`, avec résolution auto de `arm9_ovNNN.bss::`). |
| `export-ghidra` | Exporte les symboles nommés annotés de leur espace d'adressage Ghidra (`ram`, `arm9_ov000`..`arm9_ov012`, `.bss`) et de `ghidra_addr`. |
| `audit` | Audit statique rapide par module : structs locales dupliquées, globales `data_`/`bss_` chaudes et ratio de fonctions décompilées encore anonymes (`--min-struct-files`, `--min-global-files`, `--strict`). |

---

## 3. `scripts/extract_graphics.py` — Extraction des graphismes PNG

Décode les archives graphiques `.dat` extraites de la ROM (`hiraishi/`, `wata/`) et exporte portraits, icônes, sprites terrain, tilesets (LZ77 + 4bpp) et planches d'effets au format PNG.

```powershell
python scripts/extract_graphics.py
```

*(Voir [docs/assets.md](assets.md) pour le détail des formats d'archives et la structure des dossiers de sortie.)*

---

## 4. `scripts/extract_sound.py` — Extraction audio SDAT / WAV

Parse `sound_data.sdat`, extrait les séquences (`SSEQ`), banques (`SBNK`), archives d'ondes (`SWAR`/`SSAR`), décode les échantillons audio (PCM8, PCM16, IMA-ADPCM) en fichiers `.wav` et génère `tracklist.txt`.

```powershell
python scripts/extract_sound.py
```

*(Voir [docs/assets.md](assets.md) pour les détails audio et pistes de conversion MIDI/WAV.)*

---

## 5. `scripts/dump_items.py` — Catalogue & vérification des 512 objets

Extrait les 512 entrées `ItemDataEntry` (`0x48` o) depuis `nds/arm9.bin` (`0x0204a300`–`0x02053300`) et les 12 sets d'équipement (`0x02053300`), décode les tables `8` (noms) et `14` (descriptions) de `nds/filesystem/hiraishi/mv2name_{uk,fr}.dat` via la table glyphe → Unicode, vérifie l'intégrité des structures/glyphes et génère par défaut `items.md` (et `items.json` avec `--json`) dans `build/assets/<YYYY-MM-DD_HH-MM-SS>/items/`.

```powershell
# Vérifier et exporter dans build/assets/<horodatage>/items/
python scripts/dump_items.py --json

# Vérification seule sans écriture
python scripts/dump_items.py --check-only

# Surcharge explicite vers docs/items.md
python scripts/dump_items.py --md docs/items.md
```

---

## 6. `scripts/dump_bestiary.py` — Bestiaire & rencontres (305 ennemis)

Extrait les 305 entrées `EnemyDataEntry` (`0x78` o) depuis `nds/arm9.bin` (`0x02036fd0`–`0x0203fec8`), les 86 groupes de rencontre (`0x02041b60`, `0x98` o), les 800 lignes `MapEncounterRow` (`0x02054e6c`, `0x12` o) et l'ordre du Bestiaire (`g_BestiaryOrderTable`, 255 entrées dans `ov001`), décode les tables `mv2name_{uk,fr}.dat` (`0`, `3`, `5`, `6`, `8`, `12`) + `menu_mes_{uk,fr}.dat` (`[2]`, `[3]`) + `map_btlID.dat`, vérifie l'intégrité des structures/glyphes et génère par défaut `bestiary.md` (et `bestiary.json` avec `--json`) dans `build/assets/<YYYY-MM-DD_HH-MM-SS>/bestiary/`.

```powershell
# Vérifier et exporter dans build/assets/<horodatage>/bestiary/
python scripts/dump_bestiary.py --json

# Vérification seule sans écriture
python scripts/dump_bestiary.py --check-only

# Surcharge explicite vers docs/bestiary.md
python scripts/dump_bestiary.py --md docs/bestiary.md
```


---

## 7. `scripts/progress.py` — Suivi d'avancement automatique

Calcule l'avancement par module à partir de `config/**/delinks.txt`, `config/**/symbols.txt` et du rapport `objdiff-cli` (régénéré dans `build/report.json` à chaque appel ; lancer `python scripts/build.py` au préalable). Évite tout calcul manuel des totaux.

```powershell
# Tableau par module : fns/octets en C, exactes, >= seuil, match pondéré, unités complete/WIP, reste, lots estimés
python scripts/progress.py summary
python scripts/progress.py summary ov000 ov002

# Plages .text pas encore couvertes par une unité src/ (tri par adresse ou par taille, -v pour lister les fns)
python scripts/progress.py gaps ov000 --limit 10 --sort size

# Découper automatiquement le prochain lot en grappes contiguës (+ delinks.txt + briefs autonomes context + pseudo-C)
python scripts/progress.py plan ov000 --fns 50 --delinks src/ov000/lot9 --briefs build/lot_briefs
python scripts/progress.py plan ov000 --fns 50 --context

# Pré-résoudre literal pools, appels, prototypes et globales d'une plage ou d'une unité
python scripts/progress.py context ov000 0x021cc210 0x021cc69c
python scripts/progress.py context ov000 src/ov000/field_pal_copy.c

# Fonctions en C sous le seuil Phase 5 (95 %, ou 90 % pour les fns > 1 Ko), ou sous un seuil explicite
python scripts/progress.py wip ov001
python scripts/progress.py wip ov001 --below 100

# Bloc Markdown prêt à coller dans PLAN.md / JOURNAL.md
python scripts/progress.py status ov000

# Réutiliser le dernier rapport sans le régénérer
python scripts/progress.py --cached summary
```

| Sous-commande | Rôle |
| :--- | :--- |
| `summary [MODULE...]` | Tableau d'avancement (modules : `itcm`, `dtcm`, `ov000`–`ov012`, `main:game`, `main:middleware`, `main:sdk`, `main`). |
| `gaps MODULE` | Plages contiguës de fonctions sans unité `src/` (point de départ pour choisir le prochain lot). |
| `plan MODULE` | Découpe automatiquement un lot en grappes contiguës prêtes pour sous-agents (`--from`, `--fns`, `--max-bytes`, `--delinks`, `--context`, `--briefs DIR`, `--json`). `--briefs DIR` écrit 1 fichier autonome (`context` + pseudo-C Ghidra nettoyé) par grappe. |
| `context MODULE START [END]` | Pré-résout depuis `relocs.txt`/`symbols.txt`/`extract/` les literal pools (`pool_addr->symbole` et constantes brutes `pool_addr=0xVALEUR`), les appels + prototypes (`include/`/`src/`) et les globales (`--no-prototypes`, `--no-globals`, `--json`). |
| `wip MODULE [--below PCT]` | Fonctions écrites en C sous le seuil de matching, groupées par unité (cibles de la Phase 6). |
| `status [MODULE...]` | Tableau Markdown des chiffres d'avancement (par défaut : tous les modules cibles, hors `main:sdk`). |

*Les « lots estimés » supposent ~50 fonctions par lot (rythme observé en Phase 5.1).*

---

## 8. `scripts/ghidra_query.py` — Requêtes Ghidra compactes (Ghidra 12.2 / MCP 7.3+)

Interroge directement l'API REST locale du plugin Ghidra (`http://127.0.0.1:8089`, surchargeable via `GHIDRA_URL` ou `--url`) en supprimant `variant_notice`, les avertissements boilerplate répétitifs et le surcoût JSON du MCP, et résout automatiquement `arm9_ovNNN::` ainsi que `arm9_ovNNN.bss::` pour le `.bss` overlay. La synchronisation de masse des symboles vers Ghidra passe par `SyncDsd.java` (`dsd-ghidra`), et les écritures ponctuelles (structs, prototypes) par `import-types` ou Ghidra MCP.

```powershell
# Décompiler toutes les fonctions d'une unité (ordre inverse par défaut, bruit filtré ; --raw pour brut)
python scripts/ghidra_query.py decompile --unit src/ov000/field_eff_actor

# Décompiler une plage ou une liste d'adresses/symboles (résolution auto de arm9_ovNNN::)
python scripts/ghidra_query.py decompile -m ov000 --range 0x021ce77c 0x021ce8bc
python scripts/ghidra_query.py decompile -m ov000 0x021ce77c 0x021ce808 [--force] [--json]

# Désassemblage compact, lecture mémoire et XREFs en lot (auto .bss)
python scripts/ghidra_query.py disasm --unit src/ov000/field_eff_actor [--asc] [--json]
python scripts/ghidra_query.py mem -m ov000 0x021cf86c 4
python scripts/ghidra_query.py xrefs -m ov000 data_ov000_021ff2e0 g_GameState --limit 20

# Importer des structs/enums depuis include/*.h (prétraités via mwccarm -E) & chercher leurs utilisateurs
python scripts/ghidra_query.py import-types include/character.h include/field_core.h
python scripts/ghidra_query.py type-users FieldState [--field mapId]
python scripts/ghidra_query.py struct-usage -m ov000 g_FieldState FieldState

# Arbre de décompilation sur disque (GhidraMCP 7.3+, pour grep local ultra-rapide)
python scripts/ghidra_query.py tree create [--root build/decompile_tree] [--include-only ...]
python scripts/ghidra_query.py tree start
python scripts/ghidra_query.py tree status
```

*Note PowerShell 5.1 : ne pas passer `0xA,0xB` sans guillemets (PowerShell le convertit en décimal) ; utiliser des arguments séparés par des espaces, des guillemets (`"0xA,0xB"`), `--unit` ou `--range`. (En filet de sécurité, le script reconvertit ces entiers décimaux NDS avec un avertissement sur `stderr`.)*

| Sous-commande | Rôle |
| :--- | :--- |
| `decompile` (`dec`) | Pseudo-C nettoyé (ou `--raw` / `--json`) pour une liste d'adresses/noms, `--range START END` ou `--unit UNIT` (`--force`, `--asc`). |
| `disasm` (`dis`) | Désassemblage compact `adresse  instruction` via `/disassemble_function` (`--range`, `--unit`, `--asc`, `--json`). |
| `mem` | Octets hex + mots little-endian `u32`/`u16` via `/read_memory` (résolution auto `arm9_ovNNN::`). |
| `xrefs` | Références croisées en lot (`/get_xrefs_to`, single ou bulk `addresses=`) avec résolution auto `arm9_ovNNN.bss::` et fallback `main`/`itcm`/`dtcm`. |
| `import-types` | Prétraite un ou plusieurs headers `include/*.h` via `mwccarm -E` et importe leurs structs/enums/typedefs dans Ghidra (`/import_data_types`). |
| `type-users` | Liste les fonctions dont la décompilation référence un type ou un champ donné (`/find_type_users`). |
| `struct-usage` | Analyse les accès aux champs d'une struct autour d'une globale (`/analyze_struct_field_usage`, auto `.bss`). |
| `tree` | Pilote l'arbre de décompilation sur disque (`status`, `create`, `start`, `stop`) dans `build/decompile_tree/`. |
