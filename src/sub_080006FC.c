#include "common.h"

typedef struct { s32 map; u8 rest[0x30]; } TextLayer;
typedef struct { u8 pad[0x17]; u8 layer; u8 pad1[0x84 - 0x18]; TextLayer layers[4]; u8 pad2[(0x164 - 0x84) - 0xD0]; s32 textMap; } Game;
extern Game *D_03000A18;
extern s16 sub_080005BC(u8 *);                    /* start column that centres the next line */
extern void sub_08000644(u8, s16, s16, u8);       /* put glyph: glyph, column, row, color */
extern u8 sub_08012640(u8 *);                     /* length of the word */

#define TEXT_CENTERED -1
#define SCREEN_ROWS 32
#define FIRST_GLYPH ' '

/* Draws a string at tile (x, y); long centred strings are word-wrapped. Returns how many lines were added. */
u16 sub_080006FC(u8 *str, s16 x, s16 y, u8 color, s32 map)
{
  u16 extraLines = 0;
  if (map != 0)
    D_03000A18->textMap = map;
  else
    D_03000A18->textMap = D_03000A18->layers[D_03000A18->layer].map;
  if (y >= 0)
  {
    if (y <= SCREEN_ROWS - 1)
    {
    if (x != TEXT_CENTERED)
    {
      while (*str != 0)
        sub_08000644(*str++ - FIRST_GLYPH, x++, y, color);
    }
    else
    {
      u16 length = 0;
      u8 wordLength;
      while (str[length] != 0)
        length++;
      x = 15 - (length >> 1);
      if (x <= 1)
      {
        x = sub_080005BC(str);
        while (*str != 0)
        {
          wordLength = sub_08012640(str);
          if (x + wordLength <= 27)
          {
            while (wordLength--)
              sub_08000644(*str++ - FIRST_GLYPH, x++, y, color);
            x++;
            if (*str == 0)
              break;
            str++;
          }
          else
          {
            x = sub_080005BC(str);
            extraLines++;
            y++;
            if (y == SCREEN_ROWS)
              break;
          }
        }
      }
      else
      {
        while (*str != 0)
        {
          sub_08000644(*str++ - FIRST_GLYPH, x++, y, color);
          if (x > 29)
            break;
        }
      }
    }
    }
  }
  return extraLines;
}
