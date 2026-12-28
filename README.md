# Magical Starsign Décompilation (NDS)

Projet de décompilation de **Magical Starsign** sur Nintendo DS (version européenne).
L'objectif est de reconstruire le code source du jeu d'origine pour permettre à la communauté de créer du contenu (mods), découvrir les secrets du jeu ou encore créer des outils dérivés.

**Aucun fichier propriétaire (ROM, BIOS, assets) n'est inclus dans ce dépôt.**

[![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/3015-magical-starsign/)

---

## État d'avancement

**Avancement global du code jeu : `28,7 %` des fonctions (`2 153 / 7 491`) · `36,6 %` du code (`456 / 1 248 Ko`)** *(hors NitroSDK ; suivi exact via `python scripts/progress.py summary`)*

* [x] **Phase 1 — Cartographie du binaire** : mémoire cartographiée et reconstruction *matching* 16/16 validée.
* [x] **Phase 2 — Isolation du code du jeu** : séparation entre le code du jeu, le middleware et le NitroSDK.
* [x] **Phase 3 — Analyse des structures clés** : RAM, sauvegarde FLASH, moteurs d'exploration et de combat, catalogues complets ([512 objets](docs/items.md) et [305 ennemis](docs/bestiary.md)).
* [ ] **Phase 4 — Décompilation du jeu (en cours)** :
  * [x] **Cœur du jeu (`arm9`)** : **100 %** (`512 / 512` fns)
  * [x] **Menus, magie, inventaire & sauvegarde (`ov001`, `ov010`)** : **100 %** (`793 / 793` fns)
  * [ ] **Exploration, cartes, scripts & dialogues (`ov000`)** : **52 %** (`848 / 1 624` fns — *en cours*)
  * [ ] **Combat C++ (`ov002`)** : **0 %** (`0 / 3 043` fns)
  * [ ] **Scènes secondaires, réseau, `ITCM` & middleware** : **0 %** (`0 / 1 519` fns)
* [ ] **Phase 5 — Polissage 100 % *matching*** : hisser toutes les fonctions décompilées à `100 %` exact octet par octet.
* [ ] **Phase 6 — Assets & Modding (Fork)** : réassemblage complet des assets et ouverture d'un fork dédié aux mods.

---

## Structure du dépôt & Documentation

* `config/` — Configuration `ds-decomp` (sections, symboles, relocations, delinks pour ARM9, ITCM, DTCM et les 13 overlays).
* `scripts/` — Scripts d'automatisation (voir [docs/scripts.md](docs/scripts.md)) : build & vérification ([scripts/build.py](scripts/build.py)), suivi d'avancement ([scripts/progress.py](scripts/progress.py)), synchronisation des symboles ([scripts/sync_symbols.py](scripts/sync_symbols.py)), requêtes Ghidra compactes ([scripts/ghidra_query.py](scripts/ghidra_query.py)), catalogues objets/bestiaire ([scripts/dump_items.py](scripts/dump_items.py), [scripts/dump_bestiary.py](scripts/dump_bestiary.py)), extraction des graphismes PNG ([scripts/extract_graphics.py](scripts/extract_graphics.py)) et de l'audio SDAT/WAV ([scripts/extract_sound.py](scripts/extract_sound.py)).
* `docs/` — Documentation du projet :
  * [docs/install.md](docs/install.md) — Guide d'installation de l'environnement et extraction de la ROM.
  * [docs/scripts.md](docs/scripts.md) — Guide d'utilisation détaillé des scripts Python (`build.py`, `sync_symbols.py`, extracteurs).
  * [docs/architecture.md](docs/architecture.md) — Résumé vulgarisé du fonctionnement interne du jeu et index des docs.
  * [docs/overlays.md](docs/overlays.md) — Carte mémoire ARM9 détaillée et rôle des 13 overlays (`ov000` à `ov012`).
  * [docs/ram_map.md](docs/ram_map.md) — Cartographie des structures RAM majeures, sauvegarde FLASH 128 Ko, flags et RNG.
  * [docs/field_scripts.md](docs/field_scripts.md) — Moteur d'exploration (`ov000`), archives `.dat`, dialogues localisés et VM de scripts (15 opcodes).
  * [docs/battle.md](docs/battle.md) — Architecture C++ du moteur de combat (`ov002`), boucle `BattleScene` et structure `BattleUnit`.
  * [docs/assets.md](docs/assets.md) — Guide d'extraction et de conversion des sprites, tilesets, portraits, musiques et vidéos.
  * [docs/items.md](docs/items.md) — Catalogue complet des 512 objets (généré par `scripts/dump_items.py`).
  * [docs/bestiary.md](docs/bestiary.md) — Bestiaire complet des 305 ennemis et tables de rencontre (généré par `scripts/dump_bestiary.py`).
  * [docs/glossary.md](docs/glossary.md) — Glossaire des termes matériels NDS, concepts logiciels et outils de décompilation.
* `include/` — En-têtes C des structures clés (`types.h`, `arm9_common.h`, `character.h`, `game_state.h`, `save.h`, `map_info.h`, `file.h`, `gfx.h`, `nns_res.h`, `wireless.h`, `item.h`, `enemy.h`, `menu.h`, `ov010_snapshot.h`, `shop_cart.h`, `menu_item_collect.h`, `equip_stats.h`, `field*.h`, `script.h`), vérifiés avec `mwccarm`.
* `src/` — Code source C/C++ décompilé (**98 unités `arm9`**, **135 unités `ov001`**, **9 unités `ov010`**, **107 unités `ov000`** : cœur logique, scènes, initialisation, fichiers, mémoire, DMA/2D/pad, flags, planètes, sauvegarde FLASH, menus/inventaire/boutique/équipement/encyclopédie, moteur d'exploration/cartes/acteurs/dialogues/scripts, RNG/maths/heap, overlays/LZ, son, Amigo/wireless `WH`/`WXC`, stats/objets/rencontres, lecteurs de ressources C++).

---

## Démarrage rapide

Commencez avec [docs/install.md](docs/install.md) pour installer les prérequis, préparer la ROM, puis lancez :

```powershell
python scripts/build.py
```

### Que fait `scripts/build.py` exactement ?
Ce script orchestre en une seule commande les **6 étapes** de compilation, reconstruction et contrôle qualité du binaire :
1. **Découpage (`dsd delink`)** : redécoupe les binaires extraits en fichiers objets relogeables (`.o`) à partir de `config/arm9/config.yaml`.
2. **Génération du linker script (`dsd lcf`)** : crée automatiquement `arm9.lcf` et `objects.txt` (en substituant les `.o` compilés pour toute unité marquée `complete` dans `delinks.txt`).
3. **Compilation C/C++ (`mwccarm 1.2/sp4`)** : compile de manière incrémentale tous les fichiers `src/**/*.{c,cpp}` avec les flags exacts d'époque (`-proc arm946e -O4,p -interworking ...`).
4. **Édition de liens (`mwldarm 1.2/sp4`)** : assemble les objets délinkés et nos objets C compilés en un exécutable ARM9 complet (`arm9.nef`).
5. **Vérification octet par octet (`dsd check modules --fail`)** : recalcule l'empreinte de chacun des **16 modules** (`arm9`, `itcm`, `dtcm` et `ov000` à `ov012`) et échoue immédiatement si un seul octet diffère de l'original.
6. **Configuration `objdiff` (`dsd objdiff`)** : génère `build/objdiff.json` (avec support intégré de `--report` et `--diff UNIT SYMBOL` via `objdiff-cli`).

*(Voir [docs/scripts.md](docs/scripts.md) pour la documentation complète de `scripts/build.py`, `scripts/sync_symbols.py` et des extracteurs d'assets.)*

### Pourquoi s'en servir systématiquement ?
* **Filet de sécurité permanent** : à chaque renommage de symbole dans `config/`, chaque découpage de fichier ou chaque fonction réécrite en C, une seule commande garantit que les **16/16 modules restent 100 % *matching***.
* **Zéro commande manuelle à retenir** : évite les erreurs de flags du linker (`-proc arm946e -nostdlib -interworking -nodead -m Entry`) et garde la configuration `objdiff` toujours à jour.

---

## Informations techniques

### Fiche technique (supposée) de la ROM :

| Élément | Valeur |
| :--- | :--- |
| **Jeu** | Magical Starsign (EU) — `MAGICALVACA2` (`AVCP`) |
| **SDK** | NitroSDK `3.0.30002` (+ `Actimagine:VX`, `NINTENDO:BACKUP`) |
| **Compilateur** | Metrowerks CodeWarrior ARM (`mwccarm` `1.2/sp4`) |
| **Modules** | `arm9` (main), `itcm`, `dtcm`, 13 overlays (`ov000` à `ov012`) |
| **SHA-256 ROM cible** | `017088083D4F39449BF0620CAB40E90455F4846D5B7704827E3FFA408F20739B` |

### Outils utilisés

| Nom | Utilité | Version |
| :--- | :--- | :--- |
| **[Ghidra](https://github.com/NationalSecurityAgency/ghidra)** | Désassembleur & décompilateur statique *(requiert **JDK 25**)* | `v12.2` |
| **[GhidraMCP](https://github.com/bethington/ghidra-mcp)** | Plugin Ghidra + bridge MCP pour l'IA agentique *(installé via `uv`)* | `v7.3.0` |
| **[dsd-ghidra](https://github.com/AetiasHax/dsd-ghidra)** | Chargeur ROM NDS & synchronisation `dsd` ↔ Ghidra | `v0.7.0` *(compilé pour Ghidra 12.2)* |
| **[ds-decomp (`dsd`)](https://github.com/AetiasHax/ds-decomp)** | Extraction ROM, delinking, génération LCF et vérification matching 16/16 | `v0.12.1` *(patch local `.ctor`)* |
| **[objdiff](https://github.com/encounter/objdiff)** | Comparaison d'assemblage fonction par fonction & rapports de matching | `v3.8.3` |
| **mwccarm / mwldarm** | Compilateur & linker Metrowerks CodeWarrior ARM d'époque | `1.2/sp4` |
| **Python 3 + [uv](https://docs.astral.sh/uv/)** | Scripts d'automatisation (`scripts/`) & isolation du bridge `ghidra-mcp` | Python `3.12` / `uv` `0.14` |
| **JDK** | Runtime requis par Ghidra 12.2 et la compilation d'extensions | `25 LTS` |
| **Rust (`cargo`)** *(optionnel)* | Uniquement requis pour recompiler `dsd` ou la lib native de `dsd-ghidra` | `1.100+` |

*Notes :*
 - Utilisez `uv` (`uv tool install`) pour installer `ghidra-mcp-bridge` afin d'isoler ses dépendances dans un environnement virtuel dédié sans polluer votre installation Python globale.
 - `dsd-ghidra` remplace NTRGhidra pour l'import initial (y compris `ITCM`/`DTCM`, les 13 overlays et les registres I/O) et synchronise `config/` via `SyncDsd.java`.

---

## Références

Les outils et les tutos qui m'ont aidé à avancer dans le projet :
