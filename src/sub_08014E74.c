#include "common.h"

extern u8 D_030005CC[];
extern u8 D_08033D18[];
extern u8 D_08033D1C[];
extern u8 D_08033D24[];
extern u8 D_08033D2C[];
extern u8 D_0300430C[];
extern u32 *D_030001C4;
extern u16 D_03005F90;
extern u16 D_03006528;
extern u16 D_0300652A;
extern u8 D_03006520;
extern s8 D_03006522;
extern u32 D_03006524;
extern void sub_080006FC(void *, s16, s32, s32, s32);
extern s32 sub_08000D58(s32);
extern void sub_08014D10(u16, u16);
extern void sub_0801835C(s32, s32, s32);
extern void sub_0801AF24(void *, void *, ...);

void sub_08014E74(void)
{
    s32 i;
    s32 c;
    u16 k = 0x65;
    sub_0801AF24(D_030005CC, D_08033D18, sub_08000D58(4));
    sub_080006FC(D_030005CC, -1, 3, 0xF, 0);
    for (i = 0; i < 5; i++) {
        c = 0xE;
        if (i == D_03006522)
            c = 0xF;
        sub_0801AF24(D_030005CC, D_08033D1C, D_0300430C[i], 0x2F);
        sub_080006FC(D_030005CC, i * 5 + 3, 7, c, 0);
        sub_0801AF24(D_030005CC, D_08033D24, 0x2F, D_030001C4[k]);
        sub_080006FC(D_030005CC, i * 5 + 4, 8, c, 0);
        k += 2;
    }
    if (D_03006522 != -1) {
        if ((D_03006524 & 3) == 0) {
            u8 v = D_0300430C[D_03006522];
            if (v == D_030001C4[D_03006522 * 2 + 0x66]) {
                if (v != 0 && D_03005F90 == 0) {
                    sub_0801835C(3, 0x3F, 0);
                    D_03005F90 = 10;
                }
                D_03006522++;
                if (D_03006522 > 4) {
                    D_03006522 = -1;
                    sub_08014D10(D_0300652A, D_03006528);
                }
            } else {
                D_0300430C[D_03006522] = v + 1;
            }
        }
    } else {
        sub_0801AF24(D_030005CC, D_08033D18, sub_08000D58(5));
        sub_080006FC(D_030005CC, -1, 10, 0xE, 0);
        sub_0801AF24(D_030005CC, D_08033D2C, 0x23, sub_08000D58(0x57));
        sub_080006FC(D_030005CC, -1, 0xF, 0xE, 0);
        D_03006520 = 1;
    }
    if (D_03005F90 != 0)
        D_03005F90--;
    D_03006524++;
}
