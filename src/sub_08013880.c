#include "common.h"

typedef struct {
    u8 pad[0x10];
    u8 option10;
    u8 option11;
    u8 pad2[0x13];
    s8 option25;
} Game;
typedef struct { u8 pad0[4]; void *value1; u8 pad8[0x10]; void *value2; u8 pad1C[0x10]; void *value3; } MenuItems;
typedef struct { u8 pad[0xC]; MenuItems *items; } Menu;

extern u8 D_030005CC[];             /* scratch text buffer */
extern Game *D_03000A18;
extern Menu *D_0300410C;
extern const u8 D_08033CA0[];       /* "%s" */
extern const u8 D_08033CA8[];       /* "%c %s   %c %s" */
extern const u8 D_08033CCC[];       /* "%s:" */
void sub_080006FC(void *str, int x, int y, int color, int map); /* draw text; x -1 centres */
int sub_08000D58(int textId);       /* localised string */
void sub_0801AF24(void *dst, const u8 *fmt, ...); /* sprintf */

/* Draws the options menu: title, three labels, their current values and the button prompts. */
void sub_08013880(void)
{
    sub_0801AF24(D_030005CC, D_08033CA0, sub_08000D58(0x1A));
    sub_080006FC(D_030005CC, -1, 5, 0xF, 0);
    sub_0801AF24(D_030005CC, D_08033CCC, sub_08000D58(0x1F));
    sub_080006FC(D_030005CC, -1, 7, 0xE, 0);
    sub_0801AF24(D_030005CC, D_08033CCC, sub_08000D58(0x20));
    sub_080006FC(D_030005CC, -1, 9, 0xE, 0);
    sub_0801AF24(D_030005CC, D_08033CCC, sub_08000D58(0x21));
    sub_080006FC(D_030005CC, -1, 0xB, 0xE, 0);
    {
        void *dst = D_0300410C->items->value1;
        const u8 *fmt = D_08033CA0;
        int text;
        if (D_03000A18->option11)
            text = sub_08000D58(0x22);
        else
            text = sub_08000D58(0x23);
        sub_0801AF24(dst, fmt, text);
    }
    {
        void *dst = D_0300410C->items->value2;
        const u8 *fmt = D_08033CA0;
        int text;
        if (D_03000A18->option10)
            text = sub_08000D58(0x24);
        else
            text = sub_08000D58(0x25);
        sub_0801AF24(dst, fmt, text);
    }
    {
        void *dst = D_0300410C->items->value3;
        const u8 *fmt = D_08033CA0;
        int text;
        if (D_03000A18->option25 == 0)
            text = sub_08000D58(0x5C);
        else if (D_03000A18->option25 == 1)
            text = sub_08000D58(0x27);
        else
            text = sub_08000D58(0x26);
        sub_0801AF24(dst, fmt, text);
    }
    {
        int firstPrompt = sub_08000D58(0x2E);
        int secondPrompt = sub_08000D58(0x2F);
        /* '#' and '$' are the font's button glyphs */
        sub_0801AF24(D_030005CC, D_08033CA8, '#', firstPrompt, '$', secondPrompt);
    }
    sub_080006FC(D_030005CC, -1, 0xE, 0xE, 0);
}
