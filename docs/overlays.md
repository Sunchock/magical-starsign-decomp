# ARM9 Memory Map & Overlays

## ARM9 Code Layout (`0x02000000` – `0x0202CE58`)

| Address Range | Functions | Description |
|---|---:|---|
| `0x02000000` – `0x020007FF` | 18 | ARM9 BIOS SWI trampolines (`CpuSet`, `VBlankIntrWait`, `LZ77UnComp*`, etc.) |
| `0x02000800` – `0x02000B48` | 8 | NitroSDK `crt0` (`Entry`, autoload copy, CP15 init, `AutoloadCallback`) |
| `0x02000B9C` – `0x0200E398` | 512 | Game code (`NitroMain`, `Scene_MainLoop`, scene managers, core engine — 100 % in C/C++) |
| `0x0200E398` – `~0x02013B20` | 199 | Middleware (wireless `WH`/`WXC`/`DWC`, `NNS_Snd`, Actimagine VX) |
| `~0x02013B24` – `0x0202AE73` | 669 | NitroSDK `3.0.30002` (`FX`/`MTX`, `GX`, `OS`, `MI`, `PXI`, `FS`, `DGT`, `RTC`, `PM`, `TP`, `CARD`, `CTRDG`) |
| `0x0202AE74` – `0x0202CE58` | 67 | Metrowerks C/C++ runtime & MSL |

Autoload segments:
- **ITCM**: `0x01FF8000` – `0x01FFEEBF` (28,352 bytes)
- **DTCM**: `0x027E0000` – `0x027E103F` (4,160 bytes)

## Main Scene Loop & 13 Overlays

All overlays are loaded through `Overlay_LoadMainSlot` (`0x0200581C`), which dispatches across three slots:
- **Main slot (`0x021964C0`)**: `ov000` – `ov009`
- **Sub slot**: `ov010` (`0x02265420`) and `ov012` (`0x021E9560`) via `Overlay_LoadSubSlot` (`0x02005788`)
- **ITCM slot**: `ov011` (`0x01FFEEC0`) via `Overlay_LoadItcmSlot` (`0x020056F4`)

| Overlay | Load Address | Code Size | BSS Size | Slot | Scene Manager (`Scene_MainLoop` `0x020014C4`) | Role |
|---|---|---:|---:|---|---|---|
| `ov000` | `0x021964C0` | 429,600 B | 1,607,136 B | Main | `Scene_RunField` (`0x020013B0`) | Field / Overworld (`map_*.dat`, `areamap_*.dat`, `map_btlID.dat`) |
| `ov001` | `0x021964C0` | 248,960 B | 598,752 B | Main | `Scene_RunMenu` (`0x02001070`) | Main menu, equipment, save, area map (`menu_*.dat`, `menu_mes_*.dat`) |
| `ov002` | `0x021964C0` | 875,136 B | 14,720 B | Main | `Scene_RunBattle` (`0x02001294`) | Battle engine |
| `ov003` | `0x021964C0` | 29,632 B | 41,312 B | Main | `Scene_RunTitle` (`0x02000F60`) | Title screen (`title_*.dat`) |
| `ov004` | `0x021964C0` | 4,736 B | 1,049,696 B | Main | `Scene_RunMovie` (`0x02000F18`) | Mobiclip (Actimagine VX) cutscene player (`mov*.dat`) |
| `ov005` | `0x021964C0` | 73,728 B | 244,768 B | Main | `Scene_RunLobby` (`0x02000EA0`) | Wireless multiplayer lobby (`lobby_*.dat`) |
| `ov006` | `0x021964C0` | 67,936 B | 152,672 B | Main | `Scene_RunWireless` (`0x02000E34`) | Wireless / DS Download (`mobile_*.dat`) |
| `ov007` | `0x021964C0` | 61,344 B | 329,152 B | Main | `Scene_RunDemo` (`0x02000DE0`) | Real-time demos, Game Over, credits (`demo_*.dat`) |
| `ov008` | `0x021964C0` | 45,856 B | 39,616 B | Main | `Scene_RunCharMake` (`0x02000D90`) | Character creation (`cmake_*.dat`) |
| `ov009` | `0x021964C0` | 38,336 B | 301,792 B | Main | `Scene_RunAmigo` (`0x02000D3C`) | Amigo / Tag Mode (`amigo_*.dat`, `amobj*.dat`) |
| `ov010` | `0x02265420` | 9,440 B | 0 B | Sub | Loaded alongside `ov001` | Menu sub-module |
| `ov011` | `0x01FFEEC0` | 928 B | 0 B | ITCM | Loaded alongside `ov000` | Field/Overworld ITCM fast routines |
| `ov012` | `0x021E9560` | 12,992 B | 183,584 B | Sub | Loaded alongside `ov008` & `ov009` | Shared sub-module for Character Creation & Amigo Mode |
