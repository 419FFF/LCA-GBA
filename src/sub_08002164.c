#include "common.h"

typedef struct { u32 *gfx; u8 pad[0x30]; } Entry;
typedef struct {
    u16 timer; u8 pad2[0x15]; u8 f17; u8 pad18[2]; u8 state; u8 pad1B[0x84 - 0x1B];
    Entry entries[1]; u8 padB8[0x12C - 0xB8]; u8 f12C; u8 pad12D[0x174 - 0x12D]; u32 f174;
} Save;
extern Save *D_03000A18;
extern u16 D_030009D0;
extern u32 D_030009D8;
extern void (*D_030009DC)(void);
extern u8 D_030005CC[];
extern u8 D_030032AC;
extern u8 D_030001CC[];
extern u8 D_0801F540[];
extern u8 D_080310D8[];
extern void sub_08002E70(void);
extern u8 *sub_08000410(s32, s32);
extern void sub_080006FC(u8 *, s32, s16, s32, s32);
extern void sub_08000D10(s32);
extern void sub_08000D6C(void);
extern void sub_08000DFC();
extern void sub_080016E0(void);
extern void sub_0800912C(void);
extern void sub_08009168(void);
extern void sub_0800A020(void);
extern void sub_0800A7F8();
extern s32 sub_0800AC94();
extern void sub_08019350(void *, void *, u32);
extern void sub_08019368(void);

void sub_08002164(void)
{
    s32 phase = 0;
    u8 page = 0;
    u16 timer = 0;

    *(vu16 *)0x04000000 = 0;
    *(vu16 *)0x05000000 = 0;
    D_030009DC = 0;
    {
        vu32 tmp = 0xA0;
        sub_08019350((void *)&tmp, D_030001CC, 0x01000100);
    }
    sub_0800A7F8((u8)sub_0800AC94(D_0801F540), 1, 0);
    sub_08000D6C();
    sub_08000DFC(D_03000A18->f174, D_080310D8);
    sub_080016E0();
    D_03000A18->timer = 0xF;
    D_030009DC = sub_08002E70;
    while (D_03000A18->state == 6)
    {
        sub_08019368();
        if (page == 1)
        {
            *(vu16 *)0x04000008 = 5;
            *(vu16 *)0x04000000 = 0x1140;
        }
        if (page == 2)
        {
            *(vu16 *)0x04000008 = 0x85;
            *(vu16 *)0x04000000 = 0x1140;
        }
        sub_08000D10(0);
        if ((u8)(page - 1) > 1)
        {
            vu32 tmp = 0;
            sub_08019350((void *)&tmp, D_03000A18->entries[D_03000A18->f17].gfx, 0x01000200);
        }
        if (page == 0)
        {
            u8 save = D_03000A18->f12C;
            u8 *p;
            u16 y;
            D_03000A18->f12C = 4;
            p = sub_08000410(0, 0);
            D_03000A18->f12C = save;
            y = 3;
            while (y < 0x20 && *p != 0)
            {
                u16 i = 0;
                while (*p != '*' && *p != 0)
                    D_030005CC[i++] = *p++;
                D_030005CC[i] = 0;
                sub_080006FC(D_030005CC, -1, y, 0xE, 0);
                while (*p == '*')
                {
                    p++;
                    y++;
                }
            }
        }
        else
        {
            switch (page)
            {
            case 1:
                sub_0800912C();
                break;
            case 2:
                sub_08009168();
                break;
            default:
                sub_0800A020();
                break;
            }
        }
        D_030032AC = 1;
        switch (phase)
        {
        case 0:
            if (!(D_030009D8 & 1))
            {
                if (--D_03000A18->timer == 0)
                    phase = 1;
            }
            break;
        case 1:
            if ((D_030009D0 & 9) && page != 0)
                timer = 0x78;
            timer++;
            if (timer >= 120.0 && !(D_030009D8 & 1))
            {
                if (++D_03000A18->timer == 0xF)
                {
                    timer = 0;
                    page++;
                    switch (page)
                    {
                    case 1:
                        sub_0800912C();
                        break;
                    case 2:
                        sub_08009168();
                        break;
                    case 3:
                        sub_0800A7F8((u8)sub_0800AC94(D_0801F540), 1, 0);
                        break;
                    case 4:
                        D_03000A18->state = 0;
                        break;
                    }
                    phase ^= 1;
                }
            }
            break;
        }
    }
}
