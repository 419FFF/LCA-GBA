#include "common.h"

struct Layer
{
  u16 *unk0[4];            /* [3] is the layer's tile map */
  u8 pad[0x34 - 16];
};
struct Game
{
  u8 pad0[0x17];
  u8 textLayer;
  u8 pad18[0x78 - 0x18];
  struct Layer layers[1];
};
extern struct Game *D_03000A18;
/* Draws a text box frame, width x height tiles inside the border, centred horizontally at the given tile row. */
void sub_08012680(u8 row, u8 width, u8 height)
{
  u8 *base = (u8 *) D_03000A18->layers[D_03000A18->textLayer].unk0[3];
  int mapWidth;
  s32 center = (row << 5) + 0xF;
  u16 *map = (u16 *) (base + (((center - (width >> 1)) * 2) - 0x42));
  u16 y;
  u16 x;
  for (y = 0; y < (height + 2); y++)
  {
    for (x = 0; x < (width + 2); x++)
    {
      if (y == 0)
      {
        if (x == 0)
        {
          map[0] = 0xE003;
        }
        else
          if (x == (width + 1))
        {
          map[(y * 32) + x] = 0xE403;
        }
        else
        {
          map[(y * 32) + x] = 0xE004;
        }
      }
      else
      {
        mapWidth = 32;
        if (y == (height + 1))
        {
          if (x == 0)
          {
            map[y * mapWidth] = 0xE803;
          }
          else
            if (x == (width + 1))
          {
            map[(y * 32) + x] = 0xEC03;
          }
          else
          {
            map[(y * 32) + x] = 0xE804;
          }
        }
        else
          if (x == 0)
        {
          map[y * 32] = 0xE406;
        }
        else
          if (x == (width + 1))
        {
          map[(y * 32) + x] = 0xE006;
        }
        else
        {
          map[(y * 32) + x] = 0xE020;
        }
      }
    }

  }

}
