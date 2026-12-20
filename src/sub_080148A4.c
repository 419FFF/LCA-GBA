#include "common.h"

extern struct 
{
  u8 pad[0x36];
  s16 f36;
} *D_03000A18;
extern u8 D_030005CC[];
extern vu16 D_030009D0;
extern void sub_080006FC(u8 *, s16, s16, s32, s32);
int sub_080148A4(u8 *p, u8 **out)
{
  s32 x = 0;
  s32 y = 0;
  u8 c;
  D_03000A18->f36 = 0xFFFC;
  while ((c = *p) != 0)
  {
    u16 len = 0;
    u8 *q = p;
    if (x > 0x1B)
    {
      x = 0;
      y++;
    }
    if (y > 1)
    {
      break;
    }
    while ((((*q) != 0x20) && ((*q) != 0x2A)) && ((*q) != 0))
    {
      len++;
      q++;
    }

    if ((x + len) > 0x1C)
    {
      x = 0x1C;
      continue;
    }
    if ((*p) == 0x2A)
    {
      x = 0x1C;
    }
    else
      if ((*p) == 0x20)
    {
      if (x != 0)
      {
        x++;
      }
    }
    else
    {
      D_030005CC[0] = *p;
      D_030005CC[1] = 0;
      x++;
      sub_080006FC(D_030005CC, x, y + 0x11, 0xE, 0);
    }
    p++;
  }

  if (D_030009D0 & 1)
  {
    if (!(*p))
    {
      goto yes;
    }
    *out = p;
  }
  if (!(D_030009D0 & 0x3FE))
  {
    return 0;
  }
  yes:
  return 1;

}
