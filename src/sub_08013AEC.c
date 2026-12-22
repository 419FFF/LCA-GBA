#include "common.h"

typedef struct { u8 pad[0x38]; u32 count; } List;
typedef struct {
    u8 pad0[0x14]; u8 f14; u8 pad15[5]; u8 f1A; u8 pad1B[0x12E - 0x1B]; u8 f12E; u8 pad12F[7];
    u8 name[0x20]; u8 code[0x26]; List *list;
} Save;
extern Save *D_03000A18;
extern u8 D_030005CC[];
extern u16 D_030009D0;
extern u32 D_030009D8;
extern u8 D_03005F92;
extern s8 D_03005F93;
extern u8 D_03005F96;
extern u8 D_08033CA0[];
extern u8 D_08033CA8[];
extern u8 D_08033CD0[];
extern u8 *sub_08000D58(s32);
extern void sub_080006FC();
extern void sub_0800AC2C();
extern void sub_0800AC60(u8, u8 *);
extern void sub_0801835C();
extern void sub_0801AF24();

static inline u8 FindCode(List *list)
{
    u8 buf[8];
    u16 i;
    u16 j;
    for (i = 0; i < list->count; i++)
    {
        sub_0800AC60(i, buf);
        for (j = 0; buf[j] - '0' == D_03000A18->code[j]; )
        {
            j++;
            if (j == 5)
                return i;
        }
    }
    return 0xFF;
}

void sub_08013AEC(void)
{
    sub_0801AF24(D_030005CC, D_08033CA0, sub_08000D58(0x28));
    sub_080006FC(D_030005CC, -1, 3, 0xF, 0);
    sub_0801AF24(D_030005CC, D_08033CA8, 0x23, sub_08000D58(0x2E), 0x24, sub_08000D58(0x2F));
    sub_080006FC(D_030005CC, -1, 0x11, 0xE, 0);
    if (!(D_030009D8 & 3))
    {
        D_03000A18->f12E++;
        D_03000A18->f12E &= 7;
    }
    switch (D_03005F92)
    {
    case 0:
        if (D_030009D0 & 0x10)
        {
            D_03005F93++;
            sub_0801835C(0x1E, 0x3F, 0);
        }
        if (D_030009D0 & 0x20)
        {
            D_03005F93--;
            sub_0801835C(0x1E, 0x3F, 0);
        }
        if (D_03005F93 > 4)
            D_03005F93 = 0;
        if (D_03005F93 < 0)
            D_03005F93 = 4;
        if (D_030009D0 & 1)
        {
            u8 found = FindCode(D_03000A18->list);
            if (found != 0xFF)
            {
                D_03000A18->f14 = found;
                D_03005F92 = 2;
                sub_0801835C(0x37, 0x3F, 0);
            }
            else
            {
                D_03005F92 = 1;
                sub_0801835C(0x22, 0x3F, 0);
            }
        }
        sub_0801AF24(D_030005CC, D_08033CA0, sub_08000D58(0x29));
        sub_080006FC(D_030005CC, -1, 0xD, 0xE, 0);
        break;
    case 2:
        D_03000A18->f12E = 4;
        sub_0801AF24(D_030005CC, D_08033CA0, sub_08000D58(0x2B));
        sub_080006FC(D_030005CC, -1, 0xE, 0xE, 0);
        sub_0800AC2C(D_03000A18->f14, D_03000A18->name);
        sub_0801AF24(D_030005CC, D_08033CD0, sub_08000D58(0x11), D_03000A18->name);
        sub_080006FC(D_030005CC, -1, 0xF, 0xE, 0);
        if (D_030009D0 & 1)
        {
            D_03000A18->f1A = 3;
            D_03005F92 = 0;
            D_03005F96 = 1;
        }
        break;
    case 1:
        D_03000A18->f12E = 4;
        sub_0801AF24(D_030005CC, D_08033CA0, sub_08000D58(0x2C));
        sub_080006FC(D_030005CC, -1, 0xF, 0xE, 0);
        if (D_030009D0 & 1)
            D_03005F92 = 0;
        break;
    }
}
