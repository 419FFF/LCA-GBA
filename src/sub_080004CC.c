#include "common.h"

typedef struct { u8 pad[0x16C]; void *glyphs0; void *glyphs1; void *glyphs2; void *glyphTable; } GameState;
extern GameState *D_03000A18;
extern u8 D_0802B958[], D_0802C158[], D_0802C958[], D_0802D158[], D_0802D958[], D_0802E158[], D_0801F47A[];
/* data in ROM, despite the function-like name */
extern void sub_0801F45C(void);

/* Selects the font graphics and glyph table for a language. */
void sub_080004CC(u8 language) {
    switch (language) {
    case 0:
        D_03000A18->glyphs0 = D_0802C158;
        D_03000A18->glyphs1 = D_0802E158;
        D_03000A18->glyphs2 = D_0802D958;
        D_03000A18->glyphTable = D_0801F47A;
        break;
    case 2:
        D_03000A18->glyphs0 = D_0802C158;
        D_03000A18->glyphs1 = D_0802E158;
        D_03000A18->glyphs2 = D_0802D958;
        D_03000A18->glyphTable = D_0801F47A;
        break;
    case 1:
    case 3:
    case 4:
        D_03000A18->glyphs0 = D_0802B958;
        D_03000A18->glyphs1 = D_0802C958;
        D_03000A18->glyphs2 = D_0802D158;
        D_03000A18->glyphTable = sub_0801F45C;
        break;
    }
}
