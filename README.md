# Magical Starsign — Décompilation Matching (NDS)

Projet de décompilation *matching* en C/C++ de **Magical Starsign** sur Nintendo DS (version européenne `AVCP` / `MAGICALVACA2`).

L'objectif est de reconstruire un code source propre et fidèle au binaire d'origine, compilable octet par octet avec le compilateur Metrowerks CodeWarrior ARM de l'époque. Aucun fichier propriétaire (ROM, BIOS, assets) n'est inclus dans ce dépôt.

[![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/3015-magical-starsign/)

---

## Informations techniques

| Élément | Valeur |
| :--- | :--- |
| **Jeu** | Magical Starsign (EU) — `MAGICALVACA2` (`AVCP`) |
| **SDK détecté** | NitroSDK `3.0.30002` (+ `Actimagine:VX`, `NINTENDO:BACKUP`) |
| **Compilateur cible** | Metrowerks CodeWarrior ARM (`mwccarm` `1.2/sp4`) |
| **Modules** | `arm9` (main), `itcm`, `dtcm`, 13 overlays (`ov000` à `ov012`) |
| **SHA-256 ROM cible** | `017088083D4F39449BF0620CAB40E90455F4846D5B7704827E3FFA408F20739B` |

---

## État d'avancement

* [x] **Phase 1 — Socle technique & Outillage** : extraction/rebuild SHA-256 validé, configuration `ds-decomp` générée (`arm9`, `itcm`, `dtcm`, 13 overlays), relink matching **16/16 modules OK** via `mwldarm` + `scripts/build.py`.
* [x] **Phase 2 — Cartographie du binaire** : memory map NDS (ITCM/DTCM, I/O, VRAM, OAM), frontières NitroSDK `3.0.30002` / code jeu / MSL identifiées, **13 overlays** et boucle principale (`Scene_MainLoop`) cartographiés, 70 symboles ARM9 synchronisés.
* [x] **Phase 3 — Analyse dynamique & structures clés** : structures RAM majeures (`g_GameState`, `g_Characters`, `g_Inventory`, `g_StoryFlags`, `g_EventVars`, RNG MT19937), sauvegarde FLASH 128 Ko (`ov001`), moteur d'exploration / VM de scripts / dialogues (`ov000`), moteur de combat C++ (`ov002`), headers C dans `include/` vérifiés par `mwccarm`.
* [x] **Phase 4 — Socle C matching & Catalogues (`arm9`, `ov010`, catalogues)** : code jeu `arm9` (`0x02000B9C`–`0x0200E398`, 512/512 fonctions, 55 292 o) **100 % décompilé en C/C++** (**66 unités `complete`** + 32 WIP, **453/512 à 100 %**, match pondéré `95,57 %` ; tag `v1.0.0`), sauvegarde FLASH 100 % (`v1.1.0`), catalogue complet des **512 objets** ([docs/items.md](docs/items.md)), bestiaire complet des **305 ennemis** ([docs/bestiary.md](docs/bestiary.md)) et `ov010` **13/13 fonctions en C** (9 428 o, 5 `complete` + 4 WIP, `85,71 %`).
* [ ] **Phase 5 — Décompilation massive à ~95 % (Overlays)** :
  * [x] **5.1 — `ov001` (Menus, Magie, Sauvegarde, Carte, Statut, Encyclopédie)** : **780 / 780 fonctions (`100,0 %`)** / **192 032 o** en C (**65 unités `complete`** [220 fns] + 70 WIP [560 fns], **527** exactes à 100 %, match pondéré **`96,01 %`**).
  * [ ] **5.2 — `ov000` (Moteur d'exploration, cartes, scripts & dialogues)** : *en cours* sur `feature/ov000-field`.
  * [ ] **5.3–5.4 — `ov002` (combat C++) & `ov003`–`ov009`, `ov011`–`ov012`**.
* [ ] **Phase 6 — Polissage 100 % matching** : hisser les unités WIP (`arm9`, `ov010`, `ov001`, etc.) à `100,00 %` (`complete`).
* [ ] **Phase 7 — Finalisation, Assets & Modding (Fork)** : réassemblage complet des sprites/tilesets, extraction `aikyo/Archive.sar.dat`, conversion audio/vidéo et création d'un fork dédié au modding.

*(Avancement détaillé sur `main` : **1 305 fonctions** / **256 752 o** en C sur `arm9` `main:game` + `ov001` + `ov010`, dont **989 fonctions** exactes à 100 % et **136 unités `complete`** ; suivi automatique via `python scripts/progress.py summary`.)*

---

## Structure du dépôt & Documentation

* `config/` — Configuration `ds-decomp` (sections, symboles, relocations, delinks pour ARM9, ITCM, DTCM et les 13 overlays).
* `scripts/` — Scripts d'automatisation (voir [docs/scripts.md](docs/scripts.md)) : build & vérification ([scripts/build.py](scripts/build.py)), suivi d'avancement ([scripts/progress.py](scripts/progress.py)), synchronisation des symboles ([scripts/sync_symbols.py](scripts/sync_symbols.py)), catalogues objets/bestiaire ([scripts/dump_items.py](scripts/dump_items.py), [scripts/dump_bestiary.py](scripts/dump_bestiary.py)), extraction des graphismes PNG ([scripts/extract_graphics.py](scripts/extract_graphics.py)) et de l'audio SDAT/WAV ([scripts/extract_sound.py](scripts/extract_sound.py)).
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
* `include/` — En-têtes C des structures clés (`types.h`, `character.h`, `game_state.h`, `save.h`, `map_info.h`, `file.h`, `gfx.h`, `nns_res.h`, `wireless.h`, `item.h`, `enemy.h`, `menu.h`, `ov010_snapshot.h`, `shop_cart.h`, `menu_item_collect.h`, `equip_stats.h`), vérifiés avec `mwccarm`.
* `src/` — Code source C/C++ décompilé (**98 unités `arm9`** [66 `complete`, 32 WIP] + **135 unités `ov001`** [65 `complete`, 70 WIP] + **9 unités `ov010`** [5 `complete`, 4 WIP] : cœur logique, scènes, initialisation, fichiers, mémoire, DMA/2D/pad, flags, planètes, sauvegarde FLASH, menus/inventaire/boutique/équipement/encyclopédie, textes/polices, animations, RNG/maths/heap, overlays/LZ, son, Amigo/wireless `WH`/`WXC`, stats/objets/rencontres, lecteurs de ressources C++).

---

## Démarrage rapide

Consulte le guide complet dans [docs/install.md](docs/install.md) pour installer les prérequis et extraire ta propre ROM légale, puis lance :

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
