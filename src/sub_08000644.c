#include "common.h"

/* The fields of the global game state that text drawing uses. */
typedef struct {
    u8 unk0[0xC];
    u32 flags;
    u8 unk10[0xB];
    u8 keepBlankTiles;
    u8 unk1C[0x110];
    s8 language;
    u8 unk12D[0x37];
    u16 *textMap;
    u8 unk168[0x10];
    u8 *accentGlyphs;
} TextState;
extern TextState *D_03000A18;

/* Writes one font glyph (character code minus ' ') into the text tilemap at tile (x, y). */
void sub_08000644(u8 glyph, s16 x, s16 y, u8 palette) {
    u16 *map = D_03000A18->textMap;
    if (glyph == 0 || glyph == '@' - ' ') {
        if ((D_03000A18->flags & 8) || D_03000A18->keepBlankTiles != 0)
            return;
    }
    {
        s32 hflip = 0;
        if (glyph == '0' - ' ') glyph = 'O' - ' ';
        if (glyph == 0xFF - ' ') glyph = '_' - ' ';
        if (glyph == ')' - ' ') {
            glyph = '(' - ' ';
            hflip = 1;
        }
        if (D_03000A18->language == 3 || D_03000A18->language == 1) {
            /* Latin-1 inverted '!', inverted '?' and sharp s */
            if (glyph == 0xA1 - ' ') glyph = 0x0A;
            else if (glyph == 0xBF - ' ') glyph = 0x0B;
            else if (glyph == 0xDF - ' ') glyph = 0x09;
        }
        if (glyph > 0x9F)
            glyph = D_03000A18->accentGlyphs[glyph - 0xA0];
        map[x + (y << 5)] = glyph | (palette << 12) | (hflip << 10);
    }
}
