#include "common.h"

typedef struct { u8 pad[4]; s32 line0; u8 pad8[0x10]; s32 line1; u8 pad1C[0x10]; s32 line2; u8 pad30[0x10]; s32 line3; } MenuLines;
typedef struct { u8 pad[0xC]; MenuLines *lines; } Menu;
typedef struct { u8 pad[0x10]; u8 optionOn; } GameState;

extern Menu *D_0300410C;
extern GameState *D_03000A18;      /* game state */
extern u8 D_08033C54[];            /* "%s" */
extern u8 D_08033C58[];            /* "%s:" */
extern s32 sub_08000D58(s32);      /* gets a game string */
extern u8 sub_0801AF24(s32, void *, s32); /* sprintf, returns the length */
extern void sub_08012680(s32, u8, s32);   /* draws a text box frame: row, width, height */

/* Writes the menu's four lines of text and draws a box as wide as the longest one. */
void sub_08012BFC(void) {
    u8 width = 0;
    u8 length;
    s32 text;
    length = sub_0801AF24(D_0300410C->lines->line0, D_08033C54, sub_08000D58(0x57));
    if (length > width) width = length;
    length = sub_0801AF24(D_0300410C->lines->line1, D_08033C58, sub_08000D58(0x20));
    if (length > width) width = length;
    {
        s32 dest = D_0300410C->lines->line2;
        const char *fmt = (const char *)D_08033C54;
        if (D_03000A18->optionOn != 0) text = sub_08000D58(0x24); else text = sub_08000D58(0x25);
        length = sub_0801AF24(dest, (void *)fmt, text);
    }
    if (length > width) width = length;
    length = sub_0801AF24(D_0300410C->lines->line3, D_08033C54, sub_08000D58(0x4C));
    if (length > width) width = length;
    sub_08012680(8, width, 4);
}
