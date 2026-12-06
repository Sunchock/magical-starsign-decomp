# Architecture du jeu & Guide de la documentation

Ce document résume de manière accessible comment fonctionne le code de *Magical Starsign (EU)* sur Nintendo DS et présente l'organisation de la documentation du dépôt.

---

## 1. Comment fonctionne le jeu en interne ?

Sur Nintendo DS, le jeu repose sur un **squelette permanent** (`arm9`) complété par **13 modules interchangeables** (*overlays*) chargés à la demande dans la mémoire de travail (RAM).

### Du démarrage jusqu'à la boucle de jeu
1. **Démarrage matériel (`0x02000800`, `Entry` / `crt0`)** :
   - Dès que la cartouche est lancée, le code de démarrage met la mémoire `.bss` à zéro, copie les segments rapides **ITCM** (`0x01FF8000`, 28 Ko) et **DTCM** (`0x027E0000`, 4 Ko) à leur emplacement final, initialise la bibliothèque C/C++ (MSL), puis appelle `NitroMain`.
2. **Initialisation (`0x02000B9C`, `NitroMain`)** :
   - Initialise la console via **NitroSDK `3.0.30002`** : système (`OS_Init`), graphismes (`GX_Init`), fichiers (`FS_Init`), écran tactile (`TP_Init`), horloge (`RTC_Init`), gestionnaire de mémoire (*heap*) et nettoyage des écrans.
   - Vérifie les raccourcis de démarrage éventuels, puis entre dans la boucle infinie principale : **`Scene_MainLoop`** (`0x020014C4`).
3. **Le chef d'orchestre (`Scene_MainLoop`)** :
   - Le jeu fonctionne comme une **machine à états** : selon l'écran actif (titre, exploration, combat, menu, vidéo, création de personnage, mode Amigo…), `Scene_MainLoop` appelle le gestionnaire correspondant (`Scene_RunField`, `Scene_RunBattle`, `Scene_RunMenu`, etc.).
   - Chaque gestionnaire appelle **`Overlay_LoadMainSlot`** (`0x0200581C`), qui décharge l'overlay précédent et charge le nouveau à la bonne adresse mémoire :
     - **Exploration / Cartes** → `ov000` (430 Ko) + routines rapides `ITCM` (`ov011`).
     - **Menus / Inventaire / Sauvegarde** → `ov001` (249 Ko) + sous-module (`ov010`).
     - **Combats** → `ov002` (le plus gros module du jeu : **875 Ko**).
     - **Écran titre** → `ov003` | **Cinématiques vidéo** → `ov004`.
     - **Sans-fil / Lobby / Démos / Création de perso / Mode Amigo** → `ov005` à `ov009` (+ `ov012` partagé entre création de perso et mode Amigo).

### Répartition du code dans le binaire principal (`arm9`)
Le binaire principal `arm9` (`0x02000000` – `0x0202CE58`) est relativement compact (**1 473 fonctions** au total) :
- **18 fonctions** : trampolines BIOS SWI (`0x02000000`–`0x020007FF`).
- **8 fonctions** : démarrage `crt0` (`0x02000800`–`0x02000B48`).
- **512 fonctions** : **code propre au jeu** écrit par Brownie Brown (`0x02000B9C`–`0x0200E398`, 100 % décompilé en C/C++).
- **199 fonctions** : **middleware & bibliothèques** (`0x0200E398`–`~0x02013B20` : pile sans-fil/WXC/WH/DWC, audio `NNS_Snd` et décodage vidéo Actimagine VX).
- **669 fonctions** : **NitroSDK `3.0.30002`** + lecteur vidéo **Actimagine VX** (`~0x02013B24`–`0x0202AE73`).
- **67 fonctions** : bibliothèque standard **MSL** (`0x0202AE74`–`0x0202CE58`).

---

## 2. Sous-systèmes identifiés dans `arm9`

La décompilation intégrale des 512 fonctions de code jeu (`0x02000B9C`–`0x0200E398`) révèle l'architecture des modules résidents en mémoire :

- **Scènes & initialisation (`game_init`, `scene_dispatch`, `overlay_mgr`)** : `Game_InitSession` et `Scene_InitFirst` préparent la langue firmware, les tables de noms localisées et la graine `RNG_Seed(0x1105)` avant que `Scene_MainLoop` ne dispatche vers les overlays (`ov000`–`ov012`) via `Overlay_LoadMainSlot`.
- **État de partie, progression & planètes (`game_state`, `party_init`, `planet`, `flags`, `item_inv`)** : `g_GameState` (`0x02074DA8`) centralise les **Biras** (monnaie plafonnée à `999 999`), l'inventaire (`512` IDs d'objets), `2 048` flags d'histoire, `128` variables 4 bits, la formation de combat, les 5 planètes élémentaires (angles orbitaux en virgule fixe `<< 16`) et le cycle Lumière/Ténèbres. Les 30 personnages (`0x44` o) stockent leurs PV/PM en virgule fixe **Q4** (`* 16`) et calculent leurs stats depuis `g_CharBaseStatsTable`.
- **Rendu 2D, OAM, polices & tactile (`gfx_2d`, `gfx_oam`, `oam_cache`, `char_res_init`, `pal_anim`, `glyph_blit`, `text_fmt`, `touch_ctrl`)** : gestion des deux écrans 2D (`Gx2dState`), cache de tuiles/OAM (`CharResMgr`, `OamMgr`), animations de palettes, blitting de glyphes et formatage décimal via division matérielle NDS (`HW_Div`), ainsi que le filtrage de l'écran tactile (`Touch_UpdateState`).
- **Système de fichiers, compression & RNG (`file`, `fs_arc`, `pack`, `rng`, `math_vec`)** : lecture d'archives, décompression de données (`pack`), trigonométrie 256 pas / interpolation linéaire et générateur **Mersenne Twister MT19937** (`RNG_Next` / `RNG_Seed`).
- **Sans-fil local, Mode Amigo & WXC (`wh_*`, `wxc_*`, `amigo_*`, `dwc_proto`)** : couche `WH` (*Wireless Helper*) au-dessus de `NitroSDK WM`, machine à états **WXC** (*Chance Encounter*) pour les échanges automatiques du **Mode Amigo** (101 fiches de `0x70` o, génération d'identifiant de profil `Amigo_GenerateProfileId`) et polling réseau cadencé sur l'interruption **VBlank** (`Irq_VBlankHandler` / `Amigo_PollCommState`).

---

## 3. Index de la documentation du dépôt

| Fichier | Description |
| :--- | :--- |
| [README.md](../README.md) | Présentation générale du projet, informations techniques, avancement global et utilisation de `scripts/build.py`. |
| [docs/install.md](install.md) | Guide pas à pas pour installer les prérequis, extraire sa ROM légale et lancer la chaîne de build *matching*. |
| [docs/scripts.md](scripts.md) | Guide complet des scripts Python (`build.py`, `sync_symbols.py`, `extract_graphics.py`, `extract_sound.py`, `dump_items.py`, `dump_bestiary.py`). |
| [docs/architecture.md](architecture.md) | *(Ce fichier)* Vue d'ensemble vulgarisée du fonctionnement interne du jeu et index de la documentation. |
| [docs/overlays.md](overlays.md) | Référence technique détaillée de la carte mémoire ARM9, des 3 slots d'overlays et du rôle des 13 modules (`ov000` à `ov012`). |
| [docs/ram_map.md](ram_map.md) | Cartographie des structures RAM majeures (`g_GameState`, `g_Characters`, sauvegarde, inventaire, flags, RNG, scènes). |
| [docs/field_scripts.md](field_scripts.md) | Moteur d'exploration (`ov000`), archives `.dat`, dialogues localisés et VM de scripts à pile (15 opcodes). |
| [docs/battle.md](battle.md) | Architecture C++ du moteur de combat (`ov002`), boucle `BattleScene` et structure `BattleUnit`. |
| [docs/assets.md](assets.md) | Guide d'extraction et conversion des assets (sprites PNG, tilesets, portraits, musiques SDAT/WAV et vidéos). |
| [docs/items.md](items.md) | Catalogue complet des **512 objets** (noms UK/FR, catégories, prix, stats, conditions d'équipement, descriptions). |
| [docs/bestiary.md](bestiary.md) | Bestiaire complet des **305 ennemis** (ordre `#1..255`, noms UK/FR, stats Q4, résistances, capacités Jour/Nuit, EXP/Biras, drops, habitats, 86 groupes et 181 cartes de rencontre). |
| [docs/glossary.md](glossary.md) | Glossaire vulgarisé des termes matériels NDS, concepts logiciels et outils de décompilation *matching*. |
