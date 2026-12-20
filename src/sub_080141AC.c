#include "common.h"

typedef struct 
{
  u8 p0[0x14];
  u8 f14;
  u8 p15[0x21];
  u16 f36;
  u8 p38[0x170];
  u8 *f1A8;
} Glob;
typedef struct 
{
  u8 p[0x12F];
  u8 f12F;
} GlobB;
extern Glob *D_03000A18;
extern s32 D_030009D8;
extern s32 D_030042C8;
extern u8 D_030005CC[];
extern s16 D_030042CC;
extern u8 D_030042CE;
extern void sub_080006FC(void *, s32, s32, s32, s32);
void sub_080141AC(void)
{
  Glob *g = D_03000A18;
  u8 *s = g->f1A8;
  s32 y;
  u8 c;
  if ((*s) != 0)
  {
    if (!(D_030009D8 & 3))
    {
      u32 t = g->f36 + 1;
      g->f36 = t;
      if ((t & 7) == 0)
      {
        D_030042C8 -= 1;
        g->f36 = 0;
      }
    }
    y = D_030042C8;
    c = *s;
    if (c != 0)
    {
      u8 *buf = D_030005CC;
      u8 z = 0;
      loop:
      {
        u16 n = 0;
        u8 d = c;
        s32 left = -1;
        if (d != 0x2A)
        {
          do
          {
            D_030005CC[n++] = d;
            s++;
            d = *s;
          }
          while (d != 0x2A);
        }
        s++;
        buf[n] = z;
        sub_080006FC(buf, left, (s16) y, 0xE, z);
        y++;
        if (y <= 0x1F)
        {
          c = *s;
          if (c != 0)
          {
            goto loop;
          }
        }
      }

      if ((*s) != 0)
      {
        return;
      }
    }
    if (y < 0)
    {
      ((GlobB *) D_03000A18)->f12F = 0;
      D_03000A18->f14 = 0;
      D_030042CC = (D_030042CE = 0);
    }
  }
}
