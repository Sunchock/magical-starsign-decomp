# Guide d'installation — Environnement de décompilation

Ce document liste tous les outils nécessaires pour extraire la ROM, reconstruire le binaire en mode *matching*, analyser le code et vérifier les correspondances octet par octet.

> **Note légale :** Ce dépôt ne contient ni ROM, ni BIOS Nintendo DS, ni assets du jeu. Tu dois fournir ton propre dump légal de *Magical Starsign (EU)* (`SHA-256: 017088083D4F39449BF0620CAB40E90455F4846D5B7704827E3FFA408F20739B`) ainsi que ton dump `bios7.bin` (16 Ko).

---

## 1. Outils de base

| Outil | Rôle / Pourquoi il est nécessaire |
| :--- | :--- |
| **Git** (Git for Windows) | Gestion de version. **Important :** ce dépôt utilise le format `object-format=sha256` ; utilise une version récente de Git (≥ 2.40). |
| **Python 3.10+** | Exécution des scripts de build et d'automatisation (`scripts/build.py`, compilation parallèle intégrée sans besoin de Ninja). |
| **`uv`** *(optionnel)* | Recommandé pour installer `ghidra-mcp-bridge` dans un environnement virtuel isolé (`uv tool install`). |

---

## 2. Chaîne de décompilation *matching* (dans `tools/`)

Tous ces binaires sont placés localement dans le dossier `tools/` (ignoré par Git).

### `ds-decomp` (`tools/dsd.exe`)
* **Rôle :** Boîte à outils centrale pour la décompilation Nintendo DS (`AetiasHax/ds-decomp`). Elle extrait la ROM (`dsd rom extract`), découpe les binaires en objets relogeables `.o` (`dsd delink`), génère les linker scripts (`dsd lcf`), vérifie les checksums des modules (`dsd check modules`) et produit la config `objdiff` (`dsd objdiff`).
* **Installation :** Télécharger `dsd-windows-x86_64.exe` depuis les releases de [AetiasHax/ds-decomp](https://github.com/AetiasHax/ds-decomp/releases) et le renommer en `tools/dsd.exe`.
* *(Note : si tu relances `dsd init` sur cette ROM avant l'intégration du correctif amont `fix/arm9-ctor-in-text`, il faut compiler `dsd` depuis la branche patchée avec **Rust / Cargo**.)*

### Metrowerks CodeWarrior ARM (`tools/mwccarm/`)
* **Rôle :** Compilateur C/C++ (`mwccarm.exe`) et linker (`mwldarm.exe`) officiels de la Nintendo DS utilisés à l'époque pour compiler le jeu (version **`1.2/sp4`**). Indispensable pour obtenir un code machine ARM identique octet par octet à l'original (un compilateur moderne comme GCC ou une autre version de `mwccarm` génère des instructions différentes).
* **Installation :** Extraire l'archive `mwccarm` dans `tools/mwccarm/` de sorte que `tools/mwccarm/mwccarm/1.2/sp4/mwldarm.exe` et `mwccarm.exe` soient accessibles.

### `objdiff` (`tools/objdiff-cli.exe` / `objdiff.exe`)
* **Rôle :** Outil visuel et CLI (`encounter/objdiff`) qui compare côte à côte l'assembleur d'une fonction recompilée depuis notre code C avec l'assembleur original de la ROM, afin de confirmer un matching à 100 %.
* **Installation :** Télécharger depuis les releases de [encounter/objdiff](https://github.com/encounter/objdiff/releases) dans `tools/`.

---

## 3. Analyse statique & dynamique (Recommandés)

| Outil | Rôle / Pourquoi il est nécessaire |
| :--- | :--- |
| **Ghidra 12.2** (+ **JDK 25 LTS**) | Désassembleur et décompilateur statique pour explorer `arm9.bin`, `ITCM`/`DTCM` et les 13 overlays, reconstruire les structures C, renommer les fonctions et suivre les références croisées (XREFs). |
| **`dsd-ghidra`** (`AetiasHax/dsd-ghidra`) | Extension Ghidra permettant d'importer une ROM `.nds` (avec `ITCM`, `DTCM`, les 13 overlays et les registres I/O) et de synchroniser `config/arm9/config.yaml` via le script `SyncDsd.java`. *(Pour Ghidra 12.2, compiler l'extension avec JDK 25 + Gradle ≥ 9.1 tant qu'une release 12.2 officielle n'est pas publiée.)* |
| **Ghidra MCP** (`bethington/ghidra-mcp` v7.3.0) *(optionnel)* | Extension Ghidra + bridge Python (`ghidra-mcp-bridge`, installé idéalement via **`uv tool install`** pour isoler ses dépendances) exposant le projet Ghidra via le protocole MCP pour assister l'analyse par IA. |
| **DeSmuME** ou **melonDS** | Émulateurs Nintendo DS utilisés pour tester la ROM reconstruite et faire de l'analyse dynamique (inspection RAM, breakpoints, GDB stub). |

---

## 4. Mise en place initiale

1. Place tes fichiers locaux (ignorés par Git) dans `nds/` :
   * `nds/Magical_Starsign_0845_EU.nds`
   * `nds/bios7.bin`
2. Extrais la ROM dans `extract/` avec `dsd` :
   ```powershell
   .\tools\dsd.exe rom extract --rom "nds\Magical_Starsign_0845_EU.nds" --arm7-bios "nds\bios7.bin" --output-path "extract"
   ```
3. Lance le build et la vérification complète des 16 modules (`arm9`, `itcm`, `dtcm` et overlays 0 à 12) :
   ```powershell
   python scripts/build.py
   ```
   Si tout est correctement installé, les 16 vérifications affichent `OK` et `build/objdiff.json` est généré.
