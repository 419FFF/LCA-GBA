#include "common.h"

typedef struct { s32 v; u8 pad[0x30]; } Ent;
typedef struct {
    u8 pad0[0x17];
    u8 unk17;
    u8 pad18[2];
    u8 unk1A;
    u8 pad1B[0x36 - 0x1B];
    u16 unk36;
    u8 pad38[0x84 - 0x38];
    Ent e[1];
} G;
extern s32 D_03003D40;
extern G *D_03000A18;
extern u8 D_03006514;
extern u16 D_03006516;
extern u8 D_030005CC[];
extern s32 D_030042D8;
extern s32 D_030009D8;
extern u16 D_030009D0;
extern void sub_0801AE94(s32, s32, s32);
extern void sub_0801AF24(void *, s32);
extern u16 sub_080006FC(void *, s32, s32, s32, s32);
extern void sub_0801AE34(s32, s32, s32);

void sub_08014980(s32 arg0) {
    s32 i = 0;
    s32 buf = D_03003D40;
    s32 src = D_03000A18->e[D_03000A18->unk17].v;
    s32 a, b, c;
    if (D_03006514 != 0) {
        sub_0801AE94(buf, 0, 0x2800);
        sub_0801AF24(D_030005CC, arg0);
        D_03006516 = sub_080006FC(D_030005CC, -1, 0, 0xE, buf);
        D_030042D8 = 0x15;
        D_03006514 = 0;
    }
    if (!(D_030009D8 & 3)) {
        G *g = D_03000A18;
        g->unk36++;
        if (!(g->unk36 & 7)) {
            D_030042D8--;
            g->unk36 = 0;
        }
    }
    a = D_030042D8;
    if (a <= 0x14) {
        b = (a << 6) + src;
        c = (i << 6) + buf;
        do {
            if (a >= 0) {
                sub_0801AE34(b, c, 0x40);
            }
            c += 0x40;
            i++;
            b += 0x80;
            a += 2;
        } while (a <= 0x14);
    }
    if (i > D_03006516 + 0xC) {
        D_03000A18->unk1A = 1;
    }
    if (D_030009D0 & 0x3FF) {
        D_03000A18->unk1A = 1;
    }
}
