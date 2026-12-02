# Moteur d'Exploration, Scripts & Dialogues (`arm9` + `ov000`)

Ce document résume le fonctionnement du chargement de cartes, des archives `.dat`, des dialogues localisés et de la machine virtuelle (VM) de scripts d'événements dans *Magical Starsign (EU)*.

---

## 1. Format d'archives `.dat` & décompression (`arm9`)

Les données du répertoire `/hiraishi/` utilisent un format d'archive à table d'offsets uniforme lu par `arm9` :

- **En-tête d'archive** : `u32 entryCount`, suivi de `u32 offsets[entryCount]` (relatifs au début du fichier).
- **Accesseurs `arm9`** :
  - `Pack_GetEntryPtr(pack, i)` (`0x020038F8`) : retourne `(u8 *)pack + ((u32 *)pack)[i + 1]`.
  - `Pack_GetEntrySize(pack, i)` (`0x02003894`) : calcule la taille en cherchant l'offset non nul suivant.
- **I/O & compression** :
  - `File_OpenHandle` (`0x020024F8`), `File_ReadAtOffset` (`0x020025E0`), `File_ReadHeader` (`0x0200267C`).
  - `LZ_Decompress` (`0x020058E8`) : appelle `MI_UncompressLZ8` (`0x02019718`, format standard Nintendo LZ77) puis vide le cache (`DC_FlushAll`).

---

## 2. Textes & Dialogues localisés (5 langues EU)

La langue active est stockée dans les **bits `10..12` de `g_GameState.flags`** (`0..4` → `uk`, `fr`, `de`, `es`, `it`) :

| Sous-système | Fichiers `/hiraishi/` | Fonctions clés |
| :--- | :--- | :--- |
| **Noms (objets, personnages, sorts)** | `mv2name_{uk,fr,de,es,it}.dat` | `NameTable_LoadLocalized` (`0x020048D4`), `NameTable_GetStringPtr` (`0x0200476C`), `GlyphStr_CopyRange` (`0x02004734`) |
| **Dialogues d'événements** | `evt_mes_{uk,fr,de,es,it}.dat` | `Dialogue_GetLocalizedFilePath` (`ov000:0x021CBD08`), `Dialogue_LoadMapMessages` (`ov000:0x021CBF48`, décompressé LZ77) |
| **Noms de cartes / zones** | `map_{uk,fr,de,es,it}.dat`, `areamap_*.dat`, `areaicon_*.dat` | Chargés par `ov000` lors des transitions de carte |

---

## 3. Chargement de carte (`ov000`)

Lors de l'entrée dans `Field_Main` (`ov000:0x021971CC`), les sous-systèmes sont initialisés (`Script_InitArchiveHeaders` `0x021CC1A8`, etc.), puis `Field_LoadMapScriptsAndDialogues` (`ov000:0x021CBA70`) charge pour `g_GameState.currentMapId` :

- Les données d'événements de carte depuis `/hiraishi/map_evt.dat` (`Map_LoadEventData` `0x021B5F24`, blocs de 300 octets).
- Les scripts communs + le bytecode spécifique à la carte depuis `/hiraishi/evt_scp.dat` (`Script_LoadMapBytecode` `0x021CC078`, décompressé LZ77).
- Les dialogues communs + localisés depuis `/hiraishi/evt_mes_*.dat` (`Dialogue_LoadMapMessages` `0x021CBF48`).
- Les couches graphiques et logiques de carte (`/hiraishi/map_ncg.dat`, `map_ncl.dat`, `map_amp.dat`, `map_shp.dat`, `map_obj.dat`, `map_box.dat`, `map_jmp.dat`, `map_anm.dat`, `map_btlID.dat`).

---

## 4. Machine Virtuelle de Scripts (`ScriptVM_Execute`, `ov000:0x021BBF20`)

Les scripts d'événements (`evt_scp.dat`) sont exécutés par une **machine virtuelle à pile (stack VM)** de **15 opcodes** (`0x00`–`0x0E`), démarrée via `Script_StartEvent` (`0x021CAF38`) → `ScriptVM_InitContext` (`0x021BC954`) et avancée chaque frame par `ScriptVM_Update` (`0x021BC648`) :

| Opcode | Rôle | Détail |
| :--- | :--- | :--- |
| `0x00` | `LOAD_LOCAL` | Empile `stack[frame[reg] + offset]` |
| `0x01` | `PUSH_IMM` | Empile un immédiat 24 bits |
| `0x02` | `LOAD_ADDR` | Empile l'adresse `frame[reg] + offset` |
| `0x03` | `STORE_LOCAL` | Dépile dans `stack[frame[reg] + offset]` |
| `0x04` | `SYSCALL` | Appelle une fonction native du moteur (`ScriptVM_GetSyscallArgCount` `0x021C6818` + `ScriptVM_CallSyscall` `0x021C6828` : dialogues, flags, caméra, warps, combats…) |
| `0x05` | `CALL_COMMON` | Appel vers la banque de scripts communs (positionne le bit `0x10`) |
| `0x06` | `RET_COMMON` | Retour depuis la banque de scripts communs |
| `0x07` | `CALL` | Appel de sous-routine locale |
| `0x08` | `RET` | Retour (termine le script via `ScriptVM_End` `0x021C6788` si `PC == 0`) |
| `0x09` | `HALT` | Termine immédiatement le script (`ScriptVM_End`) |
| `0x0A` | `SET_FRAME_BASE` | Initialise le pointeur de frame de base |
| `0x0B` | `ADD_SP` | Ajuste le pointeur de pile (`SP += imm`) |
| `0x0C` | `JMP` | Saut inconditionnel (`PC = target`) |
| `0x0D` | `JZ` | Dépile et saute si égal à `0` |
| `0x0E` | `ALU / STACK` | 18 sous-opcodes : `0=NEG`, `1=ADD`, `2=SUB`, `3=MUL`, `4=DIV`, `5=MOD`, `6=INC`, `7=DEC`, `8=AND`, `9=OR`, `10=EQ`, `11=NE`, `12=LT`, `13=GT`, `14=LE`, `15=GE`, `16=DUP`, `17=POP` |
