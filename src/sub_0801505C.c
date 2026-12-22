#include "common.h"

extern u8 D_030005CC[];
extern u16 D_030009D0;
extern u8 *D_03000A18;
extern u8 D_0300430C[];
extern u8 D_03006518;
extern u32 D_0300651C;
extern u8 D_03006520;
extern u8 D_03006521;
extern u8 D_03006522;
extern u8 D_03006523;
extern u32 D_03006524;
extern u16 D_03006528;
extern u16 D_0300652A;
extern u8 D_08033D18[];
extern u8 D_08033D2C[];
extern u8 D_08033D34[];
extern void sub_080006FC();
extern s32 sub_08000D58();
extern void sub_0800AC60();
extern void sub_08014B1C(void);
extern void sub_08014C88(void);
extern void sub_08014E74(void);
extern void sub_0801835C();
extern void sub_0801AE94();
extern void sub_0801AF24();

void sub_0801505C(void)
{
    switch (D_03006523)
    {
    case 0:
        if (D_03006521)
            sub_08014B1C();
        sub_0801AF24(D_030005CC, D_08033D34, 0x22, D_03000A18 + 0x136, 0x22);
        sub_080006FC(D_030005CC, -1, 1, 0xF, 0);
        sub_08014E74();
        if (D_03006520 && (D_030009D0 & 9))
        {
            D_03006521 = 1;
            D_03006524 = D_0300651C = D_03006518 = D_03006522 = D_0300652A = D_03006528 = 0;
            D_03006520 = 0;
            sub_0801AE94(D_0300430C, 0, 5);
            sub_0801835C(0x37, 0x3F, 0);
            if (D_03000A18[0x14] <= 0xE)
            {
                D_03000A18[0x14]++;
                sub_0800AC60(D_03000A18[0x14], D_03000A18 + 0x156);
            }
            D_03006523++;
        }
        break;
    case 1:
        if (D_03000A18[0x14] <= 0xE)
        {
            if (D_03006521)
                sub_08014C88();
            sub_0801AF24(D_030005CC, D_08033D18, sub_08000D58(7));
            sub_080006FC(D_030005CC, -1, 1, 0xE, 0);
            sub_0801AF24(D_030005CC, D_08033D2C, 0x23, sub_08000D58(0x57));
            sub_080006FC(D_030005CC, -1, 0xF, 0xE, 0);
            if (D_030009D0 & 9)
            {
                sub_0801835C(0x37, 0x3F, 0);
                D_03006521 = 1;
                D_03006520 = D_03006524 = D_0300651C = D_03006518 = D_03006522 = D_0300652A = D_03006528 = 0;
                sub_0801AE94(D_0300430C, 0, 5);
                D_03006523 = 0;
                D_03000A18[0x1A] = 3;
            }
        }
        else
        {
            D_03006521 = 1;
            D_03006520 = D_03006524 = D_0300651C = D_03006518 = D_03006522 = D_0300652A = D_03006528 = 0;
            sub_0801AE94(D_0300430C, 0, 5);
            D_03006523 = 0;
            D_03000A18[0x12F] = 1;
            D_03000A18[0x1A] = 2;
        }
        break;
    }
}
