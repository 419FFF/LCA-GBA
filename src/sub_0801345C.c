#include "common.h"

typedef struct { u16 flags; u8 pad2[2]; s32 text; u8 pad8[8]; s16 x; s16 y; } Item;
typedef struct { u8 pad0[4]; void (*onOpen)(void); void (*onUpdate)(void); Item *items; u8 itemCount; } Menu;
typedef struct { u8 pad0[0x20]; s32 x; s32 y; u8 pad28[0x10E - 0x28]; u16 bobAngle; } Spr;
typedef struct { Spr *left; Spr *right; } Cursors;
typedef struct { u8 pad[0x1A]; u8 mode; } Game;
extern Menu *D_0300410C;            /* current menu */
extern s8 D_03004110;               /* selected item */
extern u8 D_03005F94;               /* the menu was just opened */
extern Menu D_0300609C;             /* default menu */
extern Cursors D_030041B4;
extern Game *D_03000A18;
extern s16 D_0801F058[];            /* sine table */
extern void sub_0801321C(void);
extern u32 sub_0801AFC0(s32);       /* string length */
extern void sub_080006FC(s32, s32, s32, s32, s32);  /* draw text */
extern void _call_via_r0_08019370(void (*)(void));

/* Runs the current menu for a frame: draws its items and moves the two cursors around the selected one. */
void sub_0801345C(void)
{
    u16 selectedWidth = 0;
    s32 cursorPos[3];
    Spr *left;
    Spr *right;
    s32 bob;

    if (D_0300410C != 0)
    {
        u8 i;
        sub_0801321C();
        if (D_0300410C->onOpen != 0 && D_03005F94 != 0)
        {
            D_0300410C->onOpen();
            D_03005F94 = 0;
        }
        if (D_0300410C->onUpdate != 0)
            _call_via_r0_08019370(D_0300410C->onUpdate);
        for (i = 0; i < D_0300410C->itemCount; i++)
        {
            s32 selected = D_03004110;
            s32 color = 0xE;
            u16 hidden;
            if (i == selected)
                color = 0xF;
            hidden = D_0300410C->items[i].flags & 4;
            if (hidden == 0)
            {
                if (i == selected)
                {
                    cursorPos[1] = (u16)D_0300410C->items[i].y;
                    selectedWidth = sub_0801AFC0(D_0300410C->items[i].text) + 2;
                }
                sub_080006FC(D_0300410C->items[i].text, D_0300410C->items[i].x, D_0300410C->items[i].y, color, hidden);
            }
        }
    }
    else
    {
        D_0300410C = &D_0300609C;
        D_03005F94 = 1;
    }
    cursorPos[0] = 0xF - (selectedWidth >> 1);
    left = D_030041B4.left;
    left->y = 0xC8;
    right = D_030041B4.right;
    right->y = 0xC8;
    if (D_0300410C->itemCount != 0 && D_03000A18->mode == 0 && D_0300410C != &D_0300609C)
    {
        bob = D_0801F058[(u8)left->bobAngle];
        if (bob < 0)
            bob += 0x3F;
        left->x = cursorPos[0] * 8 - (bob >> 6);
        left->y = cursorPos[1] * 8 + 2;
        right->x = (cursorPos[0] + selectedWidth) * 8 + (bob >> 6) - 4;
        right->y = cursorPos[1] * 8 + 2;
        left->bobAngle += 5;
        D_030041B4.left->bobAngle &= 0x7F;
    }
}
