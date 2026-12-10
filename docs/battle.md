# Moteur de Combat (`ov002`)

Le module de combat `ov002` (`0x021964C0`–`0x0226F8C0`, **875 Ko**, le plus volumineux du jeu) est écrit en **C++ orienté objet** (31 constructeurs statiques dans `.ctor`, allocation dynamique via `MSL_OperatorNew` `0x0202C768` et tables virtuelles dans `.data`).

> [!NOTE]
> Seuls `Battle_Main`, `BattleHeap_*`, `BattleSystem_*`, `BattleScene_{Acquire,Release,Factory}` et les singletons `.bss` sont actuellement nommés dans `config/arm9/overlays/ov002/symbols.txt` ; les autres symboles ci-dessous (`BattleScene_*`, `BattleUnit_*`) proviennent de l'analyse Ghidra (Phase 3.6) et seront synchronisés à l'ouverture de la Phase 5.3.

---

## 1. Point d'entrée & Tas mémoire dédié (`Battle_Main`, `0x021B3E84`)

Appelé par `Scene_RunBattle` (`arm9`), `Battle_Main` orchestre tout le cycle de vie d'un combat :

1. **Initialisation du tas de combat (`BattleHeap_Init`, `0x021B3F1C`)** : interroge `FS_LoadOverlayInfo` pour placer le tas NitroSDK (`OS_InitAlloc` / `OS_CreateHeap`) juste après la fin de `ov002` `.bss` (`0x0226F8C0`).
2. **Singletons C++** : acquiert `BattleSystem` (`BattleSystem_Acquire` `0x021B4388`) puis instancie la scène via `BattleScene_Acquire` (`0x022359A0`) → `BattleScene_Factory` (`0x02235EE0`, table `g_BattleSceneFactoryTable` `0x0226F67C`, taille `0x80` octets).
3. **Exécution** : appelle la méthode virtuelle `BattleScene::Run()` (`vtable + 0xA4` → `0x02235360`).
4. **Nettoyage** : libère `BattleScene` (`BattleScene_Release`), `BattleSystem` (`BattleSystem_Release`), puis restaure l'arène mémoire (`BattleHeap_Shutdown` `0x021B3EF4`).

---

## 2. Boucle de combat (`BattleScene`, vtable `0x0226BDE4`)

`BattleScene_Run` (`0x02235360`) instancie **8 sous-systèmes** (`+0x30` à `+0x4C`, détruits en ordre inverse à la fin) puis déroule 4 méthodes virtuelles :

1. **`BattleScene_OnEnter`** (`vtable + 0x3C`, `0x022352F8`) : mise en place visuelle, placement des combattants et initialisation du combat.
2. **`BattleScene_MainLoop`** (`vtable + 0x58`, `0x02234EF0`) :
   - Démarre le combat (`+0x5C`) et le premier tour (`+0x60`).
   - Boucle de tour :
     1. Sélection des commandes joueur/IA (`+0x68`).
     2. Exécution des actions du tour (`+0x6C`).
     3. Vérification de fin de combat (`BattleScene_CheckBattleEnd` `+0x78` → `0x02234898`), stockée dans `this->outcome` (`+0x28`).
     4. Fin de tour (`+0x70`) et avancée de l'horloge planétaire (`subsys[3]` `+0x3C` / `+0x40`).
     5. Préparation du tour suivant (`+0x64`).
3. **`BattleScene_OnFinish`** (`vtable + 0x7C`, `0x022346A0`) : dispatche selon `this->outcome` (`+0x28`) :
   - `1` → `BattleScene_OnVictory` (`0x022344C4`) → `g_BattleResult = 0`
   - `2` → `BattleScene_OnFlee` (`0x022341C4`) → `g_BattleResult = 2`
   - `3` → `BattleScene_OnDefeat` (`0x02233E34`) → `g_BattleResult = 1`
   - `4` → `BattleScene_OnAbort` (`0x02233E08`) → `g_BattleResult = 2`
   *(Converti vers `g_BattleResult` `0x02072EE0` par `BattleScene_ApplyResult` `0x02235538`.)*
4. **`BattleScene_OnExit`** (`vtable + 0x98`, `0x02233DE0`) : sortie propre vers `Scene_RunBattle`.

---

## 3. Structure d'un combattant (`BattleUnit`, `0x1B8` = 440 octets)

Alloué sur le tas de combat (ex. `BattleUnit_CreateAlly` `0x02202BC0` → `BattleUnit_InitBase` `0x02202C64`, vtable allié `0x02256A08`) :

| Offset | Type | Champ | Notes |
| :--- | :--- | :--- | :--- |
| `+0x00` | `void *` | `vtable` | Table virtuelle C++ (ex. `0x02256A08` pour le héros) |
| `+0x0C` | `u16` | `element` | Élément / affinité astrologique |
| `+0x0E` | `u16` | `charId` | Identifiant de personnage |
| `+0x10` | `u16` | `level` | Niveau courant |
| `+0x18` | `s32` | `maxHpQ4` | PV max en virgule fixe Q4 (`PV_max * 16`) |
| `+0x1C` | `s32` | `hpQ4` | PV courants en virgule fixe Q4 (`PV * 16`) |
| `+0x20` | `s32` | `maxMpQ4` | PM max en virgule fixe Q4 (`PM_max * 16`) |
| `+0x24` | `s32` | `mpQ4` | PM courants en virgule fixe Q4 (`PM * 16`) |
| `+0x2C` | `s32` | `power` | Puissance effective (base + équipement) |
| `+0x30` | `s32` | `defense` | Défense physique effective |
| `+0x34` | `s32` | `spirit` | Esprit / Magie effectif |
| `+0x38` | `s32` | `magicDef` | Défense magique effective |
| `+0x3C` | `s32` | `agility` | Agilité effective |
| `+0x40` | `u16[...]` | `resistances` | Pourcentages de résistances élémentaires/statuts (`100` par défaut) |
