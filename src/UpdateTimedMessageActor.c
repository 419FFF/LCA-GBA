#include "common.h"

typedef struct { u8 pad[0x1A]; u8 f1A; u8 pad2[0x12C-0x1B]; s8 f12C; } G;
extern G *D_03000A18;
extern u8 D_030005CC[];
extern u8 D_080314A4[];
extern s16 D_0801F058[];
void sub_08002F44(s32);
s32 sub_08000D58(s32);
void sub_0801AF24(void *, void *, s32);
void sub_080006FC(void *, s32, s32, s32, s32);

void UpdateTimedMessageActor(u8 *o) {
    s32 t;
    u16 c;
    s16 *tab;
    if (o[0x127] != 0) {
        sub_08002F44(2);
        o[0x128] = 0xC;
    }
    if (D_03000A18->f12C != 4) {
        sub_0801AF24(D_030005CC, D_080314A4, sub_08000D58(0x5F));
        sub_080006FC(D_030005CC, -1, 10, 14, 0);
    }
    tab = D_0801F058;
    t = *(s32 *)(o + 0x70);
    *(s32 *)(o + 0x24) = ((tab[t & 0xFF] * 3) >> 7) + 0x50;
    *(s32 *)(o + 0x70) = (t + 4) & 0xFF;
    c = ++*(u16 *)(o + 0x100);
    if ((double)(s32)c >= 240.0) {
        D_03000A18->f1A = 2;
    }
}
