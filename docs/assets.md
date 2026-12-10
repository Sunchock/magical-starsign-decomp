# Extraction & Conversion des Assets du Jeu

Ce guide explique comment extraire et convertir les ressources visuelles et sonores depuis `extract/files/` (obtenu via `dsd rom extract`) vers des formats directement lisibles (`PNG`, `WAV`, `SSEQ`, etc.) dans `build/assets/` *(dossier ignoré par Git)*.

---

## 1. Inventaire des assets dans `extract/files/`

| Dossier | Contenu | Format |
| :--- | :--- | :--- |
| `extract/files/hiraishi/` | Portraits (`mesFace.dat`), icônes (`iconFace.dat`), sprites terrain (`obj_ncg1.dat` / `obj_ncl1.dat`), tilesets de cartes (`map_ncg.dat` / `map_ncl.dat`), effets (`fldeff_*`, `fldvfx_*`), scripts (`evt_scp.dat`), dialogues (`evt_mes_*.dat`), cinématiques (`mov*u.dat` / `mov*l.dat`) | Archives `.dat` (`u32 count` + table d'offsets) + compression Nintendo LZ77 (`0x10`), tuiles 4bpp + palettes BGR555 |
| `extract/files/sound/` | `sound_data.sdat` (73 musiques `SSEQ`, 19 banques `SBNK`, 19 archives d'échantillons `SWAR`, 2 archives SFX `SSAR`) | Format standard Nintendo DS **SDAT** |
| `extract/files/aikyo/` | `Archive.sar.dat` (~10,5 Mo) : ressources du moteur de combat (`ov002`) | Archive propriétaire `sar ` / `mbr ` / `cmp ` |
| `extract/files/wata/` | 12 petits fichiers `*cell.dat` (~20 Ko) | Données de cellules UI |

---

## 2. Extraction des graphismes en PNG (`scripts/extract_graphics.py`)

Prérequis Python : **Pillow** (`pip install pillow`).

```powershell
# Tout extraire (portraits, icônes, sprites terrain, tilesets de cartes, effets)
python scripts/extract_graphics.py

# Ou cibler certaines catégories uniquement
python scripts/extract_graphics.py --only portraits,sprites
```

Sorties générées dans `build/assets/<YYYY-MM-DD_HH-MM-SS>/graphics/` *(horodaté par défaut pour ne jamais écraser un export précédent ; passer `--no-timestamp` pour écrire dans `build/assets/graphics/`)*.
- `portraits/` — 256 portraits de dialogue (`64×64` PNG, fond transparent)
- `icons/` — 23 icônes de personnages (`32×32` PNG)
- `sprites/` — 290 planches de sprites terrain (`obj_ncg1.dat` + `obj_ncl1.dat`)
- `tilesets/` — 380 planches de tiles de cartes (`map_ncg.dat` décompressé LZ77 + `map_ncl.dat`, 4bpp)
- `effects/` — 65 planches d'effets visuels terrain (`fldeff_*` et `fldvfx_*`)

> [!NOTE]
> Les planches `sprites/`, `tilesets/` et `effects/` exportent actuellement les **tuiles 8×8 brutes** avec la sous-palette `0`. C'est pourquoi certains sprites paraissent découpés en morceaux (les silhouettes complètes sont assemblées en jeu via les tables de cellules/animations `obj_anm1.dat` / `obj_amm1.dat` / `fldeff_nce.dat`) et certains tilesets ont des couleurs décalées (chaque tuile choisit sa sous-palette `0..15` via `map_amp.dat`). Le réassemblage complet est prévu en Phase 7.

---

## 3. Extraction des musiques & sons (`scripts/extract_sound.py`)

**100 % Python standard** (aucune dépendance externe).

```powershell
python scripts/extract_sound.py
```

Sorties générées dans `build/assets/<YYYY-MM-DD_HH-MM-SS>/sound/` *(horodaté par défaut ; `--no-timestamp` pour `build/assets/sound/`)*.
- `tracklist.txt` — liste complète des pistes avec leurs noms d'origine issus de la table `SYMB` (`SEQ_BGM04`, etc.).
- `sseq/` (73 musiques), `sbnk/` (19 banques d'instruments), `swar/` (19 archives d'ondes), `ssar/` (2 archives SFX).
- `wav/` — **361 échantillons audio (instruments & bruitages)** directement décodés en `.wav` lisibles (PCM8, PCM16 et NDS IMA-ADPCM).

---

## 4. Convertir les musiques `SSEQ` (MIDI / WAV) & lire les vidéos (`mov*.dat`)

### Musiques complètes (`.sseq` + `.sbnk` + `.swar` → `.mid` / `.wav`)
- **Packages Python recommandés** :
  - **`ndspy`** (`pip install ndspy`) : bibliothèque Python dédiée NDS pour lire/modifier les `SDAT`, `SSEQ`, `NARC`, `NCGR`, etc.
  - **`mido`** (`pip install mido`) : création/manipulation de fichiers MIDI (`.mid`) à partir des événements `SSEQ`.
  - **`pyfluidsynth`** (`pip install pyfluidsynth`) : rendu audio `.wav` depuis `.mid` + SoundFont `.sf2`.
- **Outils gratuits clés en main** (les plus rapides pour écouter/exporter en 1 clic) :
  - **VGMTrans** : ouvre directement `extract/files/sound/sound_data.sdat` et exporte chaque musique en **`.mid` + `.sf2`** fidèle à la DS.
  - **Nitro Studio 2** ou **vgmstream** : lecture et export direct en **`.wav`**.

### Cinématiques vidéo (`extract/files/hiraishi/mov*.dat`)
- Les cinématiques utilisent le codec propriétaire **Actimagine VX / Mobiclip** (`[SDK+Actimagine:VX]`), découpées en écran haut (`mov*u.dat`) et bas (`mov*l.dat`).
- **Conversion recommandée** : **MobiclipDecoder** (décodeur dédié aux fichiers VX/Mobiclip DS/Wii) couplé à **FFmpeg** (`ffmpeg`) pour ré-encoder en `.mp4` / `.mkv`.
