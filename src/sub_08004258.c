#include "common.h"

typedef struct { u16 a, b, c, d; } Ent;
extern u8 D_030032AC;
extern Ent D_030001CC[];
extern u16 D_030032D4[];
extern u32 D_030032CC, D_030032C8;
extern u16 D_03003D1C, D_03003D1E, D_03003D20, D_03003D22;
void sub_08019350(s32 *, void *, s32);
void sub_08003F30(void);
void sub_08003FBC(void *, u32, u16);

void sub_08004258(void) {
    u16 i;
    s32 v;
    D_030032AC = D_03003D22 = D_03003D1C = 0;
    v = 0xA0;
    sub_08019350(&v, D_030001CC, 0x01000100);
    sub_08003F30();
    sub_08003FBC(D_030001CC, D_030032CC, D_03003D20);
    sub_08003FBC(&D_030001CC[64], D_030032C8, D_03003D1E);
    for (i = 0; i < D_03003D1C * 4; i += 4) {
        D_030001CC[i].d = D_030032D4[i];
        D_030001CC[i + 1].d = D_030032D4[i + 1];
        D_030001CC[i + 2].d = D_030032D4[i + 2];
        D_030001CC[i + 3].d = D_030032D4[i + 3];
    }
}
