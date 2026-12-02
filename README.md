# Magical Starsign — Décompilation Matching (NDS)

Projet de décompilation *matching* en C/C++ de **Magical Starsign** sur Nintendo DS (version européenne `AVCP` / `MAGICALVACA2`).

L'objectif est de reconstruire un code source propre et fidèle au binaire d'origine, compilable octet par octet avec le compilateur Metrowerks CodeWarrior ARM de l'époque. Aucun fichier propriétaire (ROM, BIOS, assets) n'est inclus dans ce dépôt.

---

## Informations techniques

| Élément | Valeur |
| :--- | :--- |
| **Jeu** | Magical Starsign (EU) — `MAGICALVACA2` (`AVCP`) |
| **SDK détecté** | NitroSDK `3.0.30002` (+ `Actimagine:VX`, `NINTENDO:BACKUP`) |
| **Compilateur cible** | Metrowerks CodeWarrior ARM (`mwccarm` `2.0/sp1p5`) |
| **Modules** | `arm9` (main), `itcm`, `dtcm`, 13 overlays (`ov000` à `ov012`) |
| **SHA-256 ROM cible** | `017088083D4F39449BF0620CAB40E90455F4846D5B7704827E3FFA408F20739B` |

---

## État d'avancement

* [x] **Phase 1 — Socle technique & Outillage** : extraction/rebuild SHA-256 validé, configuration `ds-decomp` générée (`arm9`, `itcm`, `dtcm`, 13 overlays), relink matching **16/16 modules OK** via `mwldarm` + `scripts/build.py`.
* [x] **Phase 2 — Cartographie du binaire** : memory map NDS (ITCM/DTCM, I/O, VRAM, OAM), frontières NitroSDK `3.0.30002` / code jeu / MSL identifiées, **13 overlays** et boucle principale (`Scene_MainLoop`) cartographiés, 70 symboles ARM9 synchronisés.
* [x] **Phase 3 — Analyse dynamique & structures clés** : structures RAM majeures (`g_GameState`, `g_Characters`, `g_Inventory`, `g_StoryFlags`, `g_EventVars`, RNG MT19937), sauvegarde FLASH 128 Ko (`ov001`), moteur d'exploration / VM de scripts / dialogues (`ov000`), moteur de combat C++ (`ov002`), headers C dans `include/` vérifiés par `mwccarm`.
* [ ] **Phase 4 — Décompilation incrémentale en C** : intégration `mwccarm` dans `scripts/build.py`, découpage `.c` dans `delinks.txt`, puis réécriture et validation `objdiff` module par module.
* [ ] **Phase 5 — Formats de données & Modding** : documentation des archives propriétaires, puis création d'un fork dédié au modding.

---

## Structure du dépôt & Documentation

* `config/` — Configuration `ds-decomp` (sections, symboles, relocations, delinks pour ARM9, ITCM, DTCM et les 13 overlays).
* `scripts/` — Scripts d'automatisation : build & vérification ([scripts/build.py](scripts/build.py)), extraction des graphismes PNG ([scripts/extract_graphics.py](scripts/extract_graphics.py)) et de l'audio SDAT/WAV ([scripts/extract_sound.py](scripts/extract_sound.py)).
* `docs/` — Documentation du projet :
  * [docs/install.md](docs/install.md) — Guide d'installation de l'environnement et extraction de la ROM.
  * [docs/architecture.md](docs/architecture.md) — Résumé vulgarisé du fonctionnement interne du jeu et index des docs.
  * [docs/overlays.md](docs/overlays.md) — Carte mémoire ARM9 détaillée et rôle des 13 overlays (`ov000` à `ov012`).
  * [docs/ram_map.md](docs/ram_map.md) — Cartographie des structures RAM majeures, sauvegarde FLASH 128 Ko, flags et RNG.
  * [docs/field_scripts.md](docs/field_scripts.md) — Moteur d'exploration (`ov000`), archives `.dat`, dialogues localisés et VM de scripts (15 opcodes).
  * [docs/battle.md](docs/battle.md) — Architecture C++ du moteur de combat (`ov002`), boucle `BattleScene` et structure `BattleUnit`.
  * [docs/assets.md](docs/assets.md) — Guide d'extraction et de conversion des sprites, tilesets, portraits, musiques et vidéos.
  * [docs/glossary.md](docs/glossary.md) — Glossaire des termes matériels NDS, concepts logiciels et outils de décompilation.
* `include/` — En-têtes C des structures clés (`types.h`, `character.h`, `game_state.h`, `save.h`, `map_info.h`), vérifiés avec `mwccarm`.
* `src/` — *(à venir en Phase 4)* Code source C/C++ décompilé.

---

## Démarrage rapide

Consulte le guide complet dans [docs/install.md](docs/install.md) pour installer les prérequis et extraire ta propre ROM légale, puis lance :

```powershell
python scripts/build.py
```

### Que fait `scripts/build.py` exactement ?
Ce script orchestre en une seule commande les **5 étapes** de reconstruction et de contrôle qualité du binaire :
1. **Découpage (`dsd delink`)** : redécoupe les binaires extraits en fichiers objets relogeables (`.o`) à partir de `config/arm9/config.yaml`.
2. **Génération du linker script (`dsd lcf`)** : crée automatiquement le plan d'assemblage (`arm9.lcf`) et la liste des objets (`objects.txt`) avec les adresses mémoire exactes de chaque section.
3. **Édition de liens (`mwldarm`)** : assemble tous les objets (et, à terme, nos propres fichiers `.c` compilés avec `mwccarm`) en un exécutable ARM9 complet (`arm9.nef`) avec le vrai linker d'époque.
4. **Vérification octet par octet (`dsd check modules --fail`)** : recalcule l'empreinte de chacun des **16 modules** (`arm9`, `itcm`, `dtcm` et `ov000` à `ov012`) et échoue immédiatement si un seul octet diffère de l'original.
5. **Configuration `objdiff` (`dsd objdiff`)** : génère le fichier `objdiff.json` prêt à être ouvert dans `objdiff` pour comparer visuellement l'assembleur original et notre code C.

### Pourquoi s'en servir systématiquement ?
* **Filet de sécurité permanent** : à chaque renommage de symbole dans `config/`, chaque découpage de fichier ou chaque fonction réécrite en C, une seule commande garantit que les **16/16 modules restent 100 % *matching***.
* **Zéro commande manuelle à retenir** : évite les erreurs de flags du linker (`-proc arm946e -nostdlib -interworking -nodead -m Entry`) et garde la configuration `objdiff` toujours à jour.
