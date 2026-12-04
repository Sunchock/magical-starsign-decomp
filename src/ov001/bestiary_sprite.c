#include "types.h"

typedef struct BestiarySpriteState {
    u16 spriteId;
    u16 unk_02[3];
    s16 x;
    s16 y;
} BestiarySpriteState;

typedef struct BestiaryMenuFlags {
    u8 unk_00[0x128];
    u32 flags;
} BestiaryMenuFlags;

extern s16 data_ov001_021c6004[];
extern BestiarySpriteState data_02072f20;
extern BestiaryMenuFlags data_ov001_02233158;

extern void func_0200d0f4(void);
extern void func_0200d0dc(void);
extern void func_0200d0a4(void);

void Bestiary_SetEnemySprite(s32 enemyId) {
    s16 x;
    s16 y;

    switch (enemyId) {
    case 269:
        enemyId = 292;
        break;
    case 270:
        enemyId = 293;
        break;
    case 246:
        enemyId = 294;
        break;
    case 274:
        enemyId = 293;
        break;
    case 266:
        enemyId = 295;
        break;
    case 254:
        enemyId = 296;
        break;
    case 258:
        enemyId = 297;
        break;
    case 259:
        enemyId = 298;
        break;
    case 262:
        enemyId = 299;
        break;
    case 264:
        enemyId = 300;
        break;
    case 265:
        enemyId = 301;
        break;
    case 271:
    case 272:
    case 273:
        break;
    case 275:
        enemyId = 240;
        break;
    case 276:
        enemyId = 241;
        break;
    case 277:
        enemyId = 242;
        break;
    case 278:
        enemyId = 243;
        break;
    }

    x = data_ov001_021c6004[enemyId * 2];
    y = data_ov001_021c6004[enemyId * 2 + 1];
    data_02072f20.spriteId = (u16)enemyId;
    data_02072f20.x = x + 0x2C;
    data_02072f20.y = y + 0x50;
    func_0200d0f4();
    func_0200d0dc();
    func_0200d0a4();
    data_ov001_02233158.flags |= 0x80000;
}
