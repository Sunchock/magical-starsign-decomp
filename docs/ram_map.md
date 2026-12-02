# Cartographie RAM & Structures Clés (ARM9 `.bss` / `.rodata`)

Ce document recense les structures RAM majeures identifiées par analyse dynamique (diffs RAM) et recoupement d'XREFs dans `arm9` (`0x02000000`–`0x021964C0`). Tous les symboles listés ici sont synchronisés dans [`config/arm9/symbols.txt`](../config/arm9/symbols.txt).

---

## 1. Contrôle de Scène & État Global (`0x02072EC8`–`0x02072FE0`)

| Adresse | Symbole | Type | Rôle |
| :--- | :--- | :--- | :--- |
| `0x02072EC8` | `g_GameMode` | `s16` | Mode de jeu (`6` = mode démo/démarrage rapide) |
| `0x02072ED4` | `g_SceneSubState` | `s16` | Sous-état de la scène courante |
| `0x02072EE0` | `g_BattleResult` | `s16` | Résultat du dernier combat (`0` = victoire, `1` = défaite, `2` = fuite) |
| `0x02072EE8` | `g_InitialMapId` | `u32` | Identifiant de carte initial au démarrage |
| `0x02072EEC` | `g_DemoRequest` | `s16[2]` | Requête de transition vers la scène démo (`0x0E`, ex. Game Over) |
| `0x02072EF4` | `g_FieldExitReason` | `s16` | Motif de sortie de `Scene_RunField` (`1`=Combat, `2`=Menu, `3`=Film, `4`=Titre, `5`=Démo, `6`=Amigo) |
| `0x02072EF8` | `g_CurrentSceneId` | `s16` | Scène active dans `Scene_MainLoop` (`0`=Init, `1..7`=Terrain, `8`=Combat, `9`=Menu, `10`=Titre, `11`=Film, `12`=Lobby, `13`=Wireless, `14`=Démo, `16`=Amigo) |
| `0x02072F08` | `g_BattleSkipFlag` | `s16` | Si `== 2`, saute `Scene_RunBattle` et revient en terrain |
| `0x02072F3C` | `g_MagicSlots` | `u32[7]` | 7 emplacements d'éléments / magie initialisés dans `NewGame_InitMagicSlots` |
| `0x02072FE0` | `g_AmigoState` | `struct` | État du mode Amigo (`+0x88` remis à 0 à l'entrée de `Scene_RunAmigo`) |

---

## 2. Sauvegarde (`g_SaveSlotHeaders` & `g_SaveBuffer`)

- **`0x0207306C` (`g_SaveSlotHeaders`)** : en-têtes d'aperçu des slots de sauvegarde en RAM :
  - `+0x02` (`0x0207306E`) : signature ASCII `"MV2 "` (*Magical Vacation 2*)
  - `+0x0C` (`0x02073078`) : `u32 playTimeFrames` (60 Hz)
  - `+0x10` (`0x0207307C`) : `u32 money` (Kira)
  - `+0x14` (`0x02073080`) : `u16 mapId`
  - `+0x18` (`0x02073084`) : `u8 partyCount`, suivi de `u8 partyMemberIds[6]`
  - `+0x30` (`0x0207309C`) : nom du héros (glyphes 16 bits, terminateur `0xFFFF`)
  - `+0x3C` (`0x020730A8`) : `u16 level`, `u16 hp`, `u16 maxHp`, `u16 mp`, `u16 maxMp`
- **`0x021880C8` (`g_SaveBuffer`)** : tampon sérialisé de 8 Ko (`0x2000` octets, `0x021880C8`–`0x0218A0C8`) lu/écrit vers la mémoire de sauvegarde depuis `ov001` (`0x021BE600`–`0x021BF700`).

---

## 3. Personnages (`g_Characters`, `0x02073A70`–`0x02074268`)

Tableau de **30 structures de `0x44` (68) octets** (`30 * 0x44 = 0x7F8`), initialisé par `Party_InitCharacters` (`0x02001E0C`) et `Char_InitStatsForLevel` (`0x0200DB08`) depuis la table constante `g_CharBaseStatsTable` (`0x02036418`, 100 octets/entrée).

| Offset | Type | Champ | Notes |
| :--- | :--- | :--- | :--- |
| `+0x00` | `u32` | `flags / element` | Bits 0..5 = élément / classe |
| `+0x04` | `u8` | `charId` | `1`=Héros, `3`=Mokka, `4`=Lassi, `5`=Pico, `6`=Chai, `7`=Sorbet, etc. |
| `+0x08` | `s32` | `level` | Niveau courant (`1..99`) |
| `+0x0C` | `s32` | `exp` | Expérience |
| `+0x10` | `s32` | `hpQ4` | PV courants en virgule fixe Q4 (`PV * 16`) |
| `+0x14` | `s32` | `mpQ4` | PM courants en virgule fixe Q4 (`PM * 16`) |
| `+0x18` | `s32` | `maxHpQ4` | PV max en virgule fixe Q4 (`PV_max * 16`) |
| `+0x1C` | `s32` | `maxMpQ4` | PM max en virgule fixe Q4 (`PM_max * 16`) |
| `+0x20` | `s32` | `power` | Attaque / Puissance |
| `+0x24` | `s32` | `defense` | Défense physique |
| `+0x28` | `s32` | `spirit` | Esprit / Magie |
| `+0x2C` | `s32` | `magicDef` | Défense magique |
| `+0x30` | `s32` | `agility` | Agilité / Vitesse |
| `+0x34` | `u16[6]` | `equip[6]` | 6 emplacements d'équipement (arme, armure, accessoires...) |
| `+0x40` | `u8[4]` | `status / misc` | Statut / drapeaux divers |

> Les PV/stats entiers (`hpQ4 >> 4`) affichés sur le terrain / UI sont miroités dans `g_PartyStatsCache` (`0x02181DC0`).

---

## 4. État de Partie Principal (`g_GameState`, `0x02074DA8`)

Structure globale initialisée par `GameState_Init` (`0x020020CC`) et référencée dans tout `arm9` et les overlays :

| Offset | Adresse | Symbole | Type | Rôle |
| :--- | :--- | :--- | :--- | :--- |
| `+0x000` | `0x02074DA8` | `g_GameState` | `u32` | Bitfield d'état global (bits 0..1 = genre héros, bit 2 = Lumière/Ténèbres, bit 8 = phase cycle Lumière/Ténèbres) |
| `+0x004` | `0x02074DAC` | `g_PartyMemberIds` | `u8[6]` | IDs des 6 membres actifs de l'équipe (`0` = vide) |
| `+0x00A` | `0x02074DB2` | — | `u16` | `currentMapId` (indexe `g_MapInfoTable` `0x0202D430`, stride `0x16`) |
| `+0x00C` | `0x02074DB4` | `g_PartyPosX` | `u16[6]` | Coordonnées X des 6 personnages sur la carte |
| `+0x018` | `0x02074DC0` | `g_PartyPosY` | `u16[6]` | Coordonnées Y des 6 personnages sur la carte |
| `+0x024` | `0x02074DCC` | `g_PartyDir` | `u16[6]` | Orientation des 6 personnages |
| `+0x030` | `0x02074DD8` | `g_BattleFormation` | `u8[8]` | Formation de combat (ligne avant / arrière, `0xFF` = vide) |
| `+0x038` | `0x02074DE0` | — | `u16[...]` | Noms personnalisés (héros, 5 camarades, 7 noms additionnels ; `0x10` octets/nom) |
| `+0x108` | `0x02074EB0` | — | `u32` | `playTimeFrames` — temps de jeu en frames (60 Hz) |
| `+0x10C` | `0x02074EB4` | — | `u32` | `money` — argent en Kira (plafonné à `999 999`) |
| `+0x110` | `0x02074EB8` | `g_Inventory` | `u16[512]` | Quantités d'objets en inventaire, indexées par ID d'objet (`0x400` octets) |
| `+0x510` | `0x020752B8` | — | `u32` | Compteur de ticks du cycle Lumière/Ténèbres (`Planet_UpdateLightDarkCycle`) |
| `+0x514` | `0x020752BC` | — | `u32[5]` | Angles orbitaux des 5 planètes élémentaires en virgule fixe `<< 16` (`Planet_SetOrbitAngle`) |
| `+0x528` | `0x020752D0` | `g_StoryFlags` | `u8[256]` | **2 048 flags d'histoire** (1 bit/flag : `StoryFlag_Get` / `StoryFlag_Set`) |
| `+0x628` | `0x020753D0` | `g_EventVars` | `u8[64]` | **128 variables d'événement 4 bits** (nibbles : `EventVar_GetNibble`) |
| `+0x7EB` | `0x02075593` | — | `u8[800]` | Table d'état initialisée depuis `GameState_GetDefaultTableByte` |
| `+0xB0B` | `0x020758B3` | — | `u8[50]` | Journal des 50 derniers événements déclenchés (`Flag_RecordTriggeredEvent`) |

---

## 5. Autres Structures Clés

- **`0x020758E8` (`g_AmigoRecords`)** : 101 fiches Amigo/Wireless de `0x70` octets (`0x2C30` octets au total, initialisées par `Amigo_InitRecords`).
- **`0x020A26B8` (`g_RngIndex`) & `0x020A26C8` (`g_RngState[624]`)** : générateur aléatoire **Mersenne Twister MT19937** (`RNG_Next` `0x02004EBC`, `RNG_Seed` `0x02005034`, constante `g_RngMag01` en `0x020604A8`).
- **État de combat (`ov002`)** : réside dans les sections `.data` (`0x0223D500`–`0x0226BF40`) et `.bss` (`0x0226BF40`–`0x0226F8C0`) de `ov002` (31 constructeurs statiques C++ dans `.ctor`), avec accès direct à `g_GameState` (`0x02074DA8`) et `g_BattleResult` (`0x02072EE0`).
