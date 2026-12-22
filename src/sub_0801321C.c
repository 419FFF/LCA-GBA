#include "common.h"

struct Menu;
struct MenuItem { u16 flags; u16 pad; u8 *text; void (*action)(void); struct Menu *submenu; u32 pad2; };
struct Menu { u8 p[0xC]; struct MenuItem *items; u8 itemCount; };

#define MENU_ITEM_OPTION  1   /* changed with left/right */
#define MENU_ITEM_SUBMENU 2
#define MENU_ITEM_ACTION  8
#define A_BUTTON     0x01
#define B_BUTTON     0x02
#define START_BUTTON 0x08
#define DPAD_RIGHT   0x10
#define DPAD_LEFT    0x20
#define DPAD_UP      0x40
#define DPAD_DOWN    0x80

extern struct Menu *D_0300410C;          /* current menu */
extern struct Menu D_03006074, D_0300609C; /* main menu, title screen */
extern s8 D_03004110;                    /* cursor */
extern u16 D_030009D0;                   /* newly pressed keys */
extern u32 D_030009D8;                   /* frame counter */
extern u16 D_03005F90;                   /* frames left after Start on the title screen */
extern u8 D_03005F94;                    /* menu needs redrawing */
extern u8 D_08033CA0[], D_08033CC0[];    /* "%s", " " */
extern s32 sub_08000D58(s32);            /* get localized string */
extern void sub_0801835C(s32, s32, s32); /* play sound */
extern void sub_0801AF24(void *, void *, ...); /* sprintf */
extern void sub_08019370(void (*)(void));      /* call through pointer */

/* Per-frame menu input: the title screen's blinking "press start", then cursor movement, selection and going back. */
void sub_0801321C(void) {
    struct MenuItem *item;
    if (D_0300410C == &D_0300609C) {
        D_030009D0 = D_030009D0 & START_BUTTON;
        if (D_030009D0 != 0) {
            if (D_03005F90 == 0) {
                sub_0801835C(0x38, 0x3F, 0);
                D_03005F90 = 60;
                goto l4;
            }
            goto l5;
        }
    }
l4:
    if (D_03005F90 != 0) {
l5:
        if (D_030009D8 & 8) {
            u8 *text = D_0300410C->items->text;
            sub_0801AF24(text, D_08033CA0, sub_08000D58(0x15));
        } else {
            sub_0801AF24(D_0300410C->items->text, D_08033CC0);
        }
        D_03005F90--;
        if (D_03005F90 == 0) {
            D_03005F94 = 1;
            D_0300410C = &D_03006074;
        }
        return;
    }
    if ((D_030009D0 & (DPAD_RIGHT | DPAD_LEFT)) && (D_0300410C->items[D_03004110].flags & MENU_ITEM_OPTION)) {
        sub_0801835C(0x1E, 0x3F, 0);
        if (D_0300410C->items[D_03004110].action != 0)
            sub_08019370(D_0300410C->items[D_03004110].action);
    }
    if (D_0300410C->itemCount > 1) {
        if (D_030009D0 & DPAD_UP) {
            sub_0801835C(0x1E, 0x3F, 0);
            if (D_03004110 != 0) D_03004110--;
        }
        if (D_030009D0 & DPAD_DOWN) {
            sub_0801835C(0x1E, 0x3F, 0);
            if (D_03004110 < D_0300410C->itemCount - 1) D_03004110++;
        }
    }
    if ((D_030009D0 & A_BUTTON) && (sub_0801835C(0x38, 0x3F, 0), D_0300410C->items != 0)) {
        item = (struct MenuItem *)((u8 *)(D_03004110 * 20) + (u32)D_0300410C->items);
        if (item->flags & MENU_ITEM_SUBMENU) {
            D_0300410C = item->submenu;
            D_03005F94 = 1;
            D_03004110 = 0;
            return;
        }
        if (((item->flags & MENU_ITEM_OPTION) || (item->flags & MENU_ITEM_ACTION)) && item->action != 0)
            item->action();
    } else if (D_030009D0 & B_BUTTON) {
        if (D_0300410C == &D_03006074) {
            D_03005F94 = 1;
            D_0300410C = &D_0300609C;
            D_03004110 = 0;
            return;
        }
        D_03005F94 = 1;
        D_0300410C = &D_03006074;
        D_03005F90 = 0;
        D_03004110 = 0;
    }
}
