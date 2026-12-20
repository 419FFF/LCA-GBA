#include "common.h"

struct E { u8 p[0xFC]; u16 a; u16 b; };
extern struct E *D_030042E0[];
extern u16 D_03004634[], D_0300463C[];
extern s16 D_03004334[];
extern u8 D_030005CC[];
extern u8 D_08033CF4[];
extern u8 D_0300434A;
extern u32 D_03006530[];
extern u8 *D_03000A18;
extern s32 sub_08000D58(s32);
extern void sub_0801AF24(void *, void *, ...);
extern void sub_080006FC(void *, s32, s32, s32, s32);
extern u8 sub_0800AC94(u32);
extern void sub_0800AC2C(u8, u8 *);
void sub_0801468C(void) {
    s32 off = 0;
    u16 i;
    s16 t;
    s16 u;
    for (i = 0; (s32)i < D_03004334[0]; i++) {
        D_030042E0[i]->a = D_03004634[i];
        D_030042E0[i]->b = D_0300463C[i];
    }
    t = D_03004334[1];
    if (t == 0) {
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0xE));
        sub_080006FC(D_030005CC, -1, 0, 0xE, t);
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0xF));
        sub_080006FC(D_030005CC, -1, 1, 0xE, t);
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x10));
        sub_080006FC(D_030005CC, -1, 2, 0xE, t);
    } else {
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x60));
        sub_080006FC(D_030005CC, -1, 1, 0xE, 0);
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x61));
        sub_080006FC(D_030005CC, -1, 2, 0xE, 0);
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x62));
        sub_080006FC(D_030005CC, -1, 3, 0xE, 0);
    }
    sub_0800AC2C(sub_0800AC94(D_03006530[D_0300434A]), D_03000A18 + 0x136);
    if (*(s8 *)(D_03000A18 + 0x12C) == 0) {
        u = D_03004334[1];
        if (u == 0) {
            off = 2;
            sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x63));
            sub_080006FC(D_030005CC, -1, 0x11, 0xE, u);
        }
    }
    sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x11));
    sub_080006FC(D_030005CC, -1, 0x10 - off, 0xF, 0);
    sub_0801AF24(D_030005CC, D_08033CF4, D_03000A18 + 0x136);
    sub_080006FC(D_030005CC, -1, 0x11 - off, 0xE, 0);
}
