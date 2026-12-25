#include "common.h"

/* Game text state fields used when converting characters to font tiles. */
struct GameTextState {
    u8 unk0[0xC];
    u32 flags;          /* 0x0C */
    u8 unk10[0xB];      /* 0x10..0x1A */
    u8 keepBlankTiles;  /* 0x1B */
    u8 unk1C[0x110];    /* 0x1C..0x12B */
    s8 language;        /* 0x12C: 1 and 3 use Latin-1 accented characters */
    u8 unk12D[0x37];    /* 0x12D..0x163 */
    u16 *textMap;       /* 0x164 */
    u8 unk168[0x10];    /* 0x168..0x177 */
    u8 *accentGlyphs;   /* 0x178: glyphs for characters 0xA0..0x3FF */
};
extern struct GameTextState *D_03000A18;

/* Converts a raw character code into a font tilemap entry (palette 14):
 * normalises the ASCII special cases and looks up accented glyphs. */
u32 sub_08011F58(u16 ch)
{
  u16 glyph = ch;
  u32 hflip = 0;
  if (glyph == ' ') glyph = '@';
  glyph -= ' ';
  if (glyph == '0' - ' ') glyph = 'O' - ' ';
  if (glyph == 0xFF - ' ') glyph = '_' - ' ';
  if (glyph == ')' - ' ') { glyph = '(' - ' '; hflip = 1; }
  if (D_03000A18->language == 3 || D_03000A18->language == 1) {
    if (glyph == 0xA1 - ' ') glyph = 0x0A;
    else if (glyph == 0xBF - ' ') glyph = 0x0B;
    else if (glyph == 0xDF - ' ') glyph = 9;
  }
  if ((u32)((glyph - 0xA0) << 16) <= 0x035F0000)
    glyph = D_03000A18->accentGlyphs[glyph - 0xA0] | (hflip << 10);
  return glyph | 0xE000;
}
