#include "common.h"

typedef struct { u8 pad[0x38]; u32 count; } LevelList;
typedef struct {
    u8 pad0[0x14]; u8 level; u8 pad15[5]; u8 nextScreen; u8 pad1B[0x12E - 0x1B]; u8 animFrame; u8 pad12F[7];
    u8 levelName[0x20]; u8 password[0x26]; LevelList *levels;
} Game;

enum { PASSWORD_ENTRY, PASSWORD_WRONG, PASSWORD_ACCEPTED };

extern Game *D_03000A18;          /* game state */
extern u8 D_030005CC[];           /* text buffer */
extern u16 D_030009D0;            /* newly pressed keys */
extern u32 D_030009D8;            /* frame counter */
extern u8 D_03005F92;             /* password screen state */
extern s8 D_03005F93;             /* selected password symbol */
extern u8 D_03005F96;             /* leave the screen */
extern u8 D_08033CA0[];           /* "%s" */
extern u8 D_08033CA8[];           /* "%c %s   %c %s" */
extern u8 D_08033CD0[];           /* "%s%s" */
extern u8 *sub_08000D58(s32);     /* get localized string */
extern void sub_080006FC();       /* draw text */
extern void sub_0800AC2C();       /* read a level's name */
extern void sub_0800AC60(u8, u8 *); /* read a level's password */
extern void sub_0801835C();       /* play sound */
extern void sub_0801AF24();       /* sprintf */

static inline u8 FindLevelByPassword(LevelList *levels)
{
    u8 password[8];
    u16 i;
    u16 j;
    for (i = 0; i < levels->count; i++)
    {
        sub_0800AC60(i, password);
        for (j = 0; password[j] - '0' == D_03000A18->password[j]; )
        {
            j++;
            if (j == 5)
                return i;
        }
    }
    return 0xFF;
}

/* Per-frame update of the level password screen: moves the cursor, checks the entered password and shows the result. */
void sub_08013AEC(void)
{
    sub_0801AF24(D_030005CC, D_08033CA0, sub_08000D58(0x28));
    sub_080006FC(D_030005CC, -1, 3, 0xF, 0);
    sub_0801AF24(D_030005CC, D_08033CA8, 0x23, sub_08000D58(0x2E), 0x24, sub_08000D58(0x2F));
    sub_080006FC(D_030005CC, -1, 0x11, 0xE, 0);
    if (!(D_030009D8 & 3))
    {
        D_03000A18->animFrame++;
        D_03000A18->animFrame &= 7;
    }
    switch (D_03005F92)
    {
    case PASSWORD_ENTRY:
        if (D_030009D0 & 0x10) /* right */
        {
            D_03005F93++;
            sub_0801835C(0x1E, 0x3F, 0);
        }
        if (D_030009D0 & 0x20) /* left */
        {
            D_03005F93--;
            sub_0801835C(0x1E, 0x3F, 0);
        }
        if (D_03005F93 > 4)
            D_03005F93 = 0;
        if (D_03005F93 < 0)
            D_03005F93 = 4;
        if (D_030009D0 & 1) /* A */
        {
            u8 level = FindLevelByPassword(D_03000A18->levels);
            if (level != 0xFF)
            {
                D_03000A18->level = level;
                D_03005F92 = PASSWORD_ACCEPTED;
                sub_0801835C(0x37, 0x3F, 0);
            }
            else
            {
                D_03005F92 = PASSWORD_WRONG;
                sub_0801835C(0x22, 0x3F, 0);
            }
        }
        sub_0801AF24(D_030005CC, D_08033CA0, sub_08000D58(0x29));
        sub_080006FC(D_030005CC, -1, 0xD, 0xE, 0);
        break;
    case PASSWORD_ACCEPTED:
        D_03000A18->animFrame = 4;
        sub_0801AF24(D_030005CC, D_08033CA0, sub_08000D58(0x2B));
        sub_080006FC(D_030005CC, -1, 0xE, 0xE, 0);
        sub_0800AC2C(D_03000A18->level, D_03000A18->levelName);
        sub_0801AF24(D_030005CC, D_08033CD0, sub_08000D58(0x11), D_03000A18->levelName);
        sub_080006FC(D_030005CC, -1, 0xF, 0xE, 0);
        if (D_030009D0 & 1)
        {
            D_03000A18->nextScreen = 3;
            D_03005F92 = PASSWORD_ENTRY;
            D_03005F96 = 1;
        }
        break;
    case PASSWORD_WRONG:
        D_03000A18->animFrame = 4;
        sub_0801AF24(D_030005CC, D_08033CA0, sub_08000D58(0x2C));
        sub_080006FC(D_030005CC, -1, 0xF, 0xE, 0);
        if (D_030009D0 & 1)
            D_03005F92 = PASSWORD_ENTRY;
        break;
    }
}
