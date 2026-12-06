#include "ov010_snapshot.h"

void Ov010_UnpackActorStates(Ov010PackedActor *src) {
    Ov010ActorState *dst = data_0217f790;
    Ov010ActorState *dst2 = data_02180aa8;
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

        dst->unk_40 = src->unk_14;
        dst->unk_7E = src->unk_24;
        dst->flagsA8.b0 = src->flags34.b0;
        dst->flagsA8.b1 = src->flags34.b1;
        dst->unk_6E = src->unk_1A;
        dst->unk_6C = src->unk_18;
        dst->unk_86 = src->unk_2A;
        dst->unk_72 = src->unk_1C;
        dst->unk_7C = src->unk_22;
        dst->unk_76 = src->unk_1E;
        dst->unk_78 = src->unk_20;

        dst->flagsA8.b2_4 = src->flags34.b2_4;
        dst->flagsA8.b5 = src->flags34.b5;
        dst->flagsA8.b10 = src->flags34.b6;
        dst->flagsA8.b16 = src->flags34.b7;
        dst->flagsA8.b17 = src->flags34.b8;
        dst->flagsA8.b18 = src->flags34.b9;
        dst->flagsA8.b24 = src->flags34.b10;
        dst->flagsA8.b25 = src->flags34.b11;
        dst->flagsA8.b26_27 = src->flags34.b12_13;
        dst->flagsA8.b30 = src->flags34.b14;
        dst->flagsAC.b0 = src->flags34.b15;
        dst->flagsAC.b1 = src->flags34.b16;
        dst->flagsB4.b23 = src->flags34.b17;

        dst->flagsAC.b2 = src->flags38.b0;
        dst->flagsAC.b3 = src->flags38.b1;
        dst->flagsAC.b4 = src->flags38.b2;
        dst->flagsAC.b5_12 = src->flags38.b3_10;
        dst->flagsAC.b13_17 = src->flags38.b11_15;
        dst->flagsAC.b18_23 = src->flags38.b16_21;
        dst->flagsAC.b24 = src->flags38.b22;
        dst->flagsAC.b25_29 = src->flags38.b23_27;

        dst->unk_80 = src->unk_26;
        dst->unk_82 = src->unk_28;
        dst->unk_A0 = src->unk_2C;
        dst->unk_A2 = src->unk_2E;
        dst->unk_A4 = src->unk_30;

        Mem_Copy(dst, dst2, 0xBC);
        i++;
        dst++;
        dst2++;
        src++;
    } while (i < 0x1A);
}
