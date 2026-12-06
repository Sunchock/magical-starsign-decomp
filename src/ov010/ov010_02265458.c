#include "ov010_snapshot.h"

void Ov010_PackActorStates(Ov010PackedActor *dst) {
    Ov010ActorState *src = data_0217f790;
    u16 i = 0;

    do {
        u16 j;
        dst->unk_00[0] = src->unk_00[0];
        dst->unk_00[1] = src->unk_00[1];
        dst->unk_00[2] = src->unk_00[2];
        dst->unk_00[3] = src->unk_00[3];
        dst->unk_00[4] = src->unk_00[4];
        dst->unk_00[5] = src->unk_00[5];

        j = 0;
        do {
            dst->pairs[j][0] = src->pairs[j][0];
            dst->pairs[j][1] = src->pairs[j][1];
            j++;
        } while (j < 2);

        dst->unk_14 = src->unk_40;
        dst->unk_18 = src->unk_6C;
        dst->unk_1A = src->unk_6E;
        dst->unk_1C = src->unk_72;
        dst->unk_1E = src->unk_76;
        dst->unk_20 = src->unk_78;
        dst->unk_22 = src->unk_7C;
        dst->unk_24 = src->unk_7E;
        dst->unk_26 = src->unk_80;
        dst->unk_28 = src->unk_82;
        dst->unk_2A = src->unk_86;

        dst->flags34.b0 = src->flagsA8.b0;
        dst->flags34.b1 = src->flagsA8.b1;
        dst->flags34.b2_4 = src->flagsA8.b2_4;
        dst->flags34.b5 = src->flagsA8.b5;
        dst->flags34.b6 = src->flagsA8.b10;
        dst->flags34.b7 = src->flagsA8.b16;
        dst->flags34.b8 = src->flagsA8.b17;
        dst->flags34.b9 = src->flagsA8.b18;
        dst->flags34.b10 = src->flagsA8.b24;
        dst->flags34.b11 = src->flagsA8.b25;
        dst->flags34.b12_13 = src->flagsA8.b26_27;
        dst->flags34.b14 = src->flagsA8.b30;
        dst->flags34.b15 = src->flagsAC.b0;
        dst->flags34.b16 = src->flagsAC.b1;
        dst->flags34.b17 = src->flagsB4.b23;

        dst->flags38.b0 = src->flagsAC.b2;
        dst->flags38.b1 = src->flagsAC.b3;
        dst->flags38.b2 = src->flagsAC.b4;
        dst->flags38.b3_10 = src->flagsAC.b5_12;
        dst->flags38.b11_15 = src->flagsAC.b13_17;
        dst->flags38.b16_21 = src->flagsAC.b18_23;
        dst->flags38.b22 = src->flagsAC.b24;
        dst->flags38.b23_27 = src->flagsAC.b25_29;

        i++;
        dst->unk_2C = src->unk_A0;
        dst->unk_2E = src->unk_A2;
        dst->unk_30 = src->unk_A4;
        src++;
        dst++;
    } while (i < 0x1A);
}
