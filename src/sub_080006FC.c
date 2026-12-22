#include "common.h"

typedef struct { s32 a; u8 rest[0x30]; } T;
typedef struct { u8 pad[0x17]; u8 f17; u8 pad1[0x84 - 0x18]; T t[4]; u8 pad2[(0x164 - 0x84) - 0xD0]; s32 f164; } G;
extern G *D_03000A18;
extern s16 sub_080005BC(u8 *);
extern void sub_08000644(u8, s16, s16, u8);
extern u8 sub_08012640(u8 *);
u16 sub_080006FC(u8 *s, s16 x, s16 y, u8 c, s32 a4)
{
  u16 n = 0;
  if (a4 != 0)
    D_03000A18->f164 = a4;
  else
    D_03000A18->f164 = D_03000A18->t[D_03000A18->f17].a;
  if (y >= 0)
  {
    if (y <= 0x1F)
    {
    if (x != -1)
    {
      while (*s != 0)
        sub_08000644(*s++ - 0x20, x++, y, c);
    }
    else
    {
      u16 i = 0;
      u8 len;
      while (s[i] != 0)
        i++;
      x = 0xF - (i >> 1);
      if (x <= 1)
      {
        x = sub_080005BC(s);
        while (*s != 0)
        {
          len = sub_08012640(s);
          if (x + len <= 0x1B)
          {
            while (len--)
              sub_08000644(*s++ - 0x20, x++, y, c);
            x++;
            if (*s == 0)
              break;
            s++;
          }
          else
          {
            x = sub_080005BC(s);
            n++;
            y++;
            if (y == 0x20)
              break;
          }
        }
      }
      else
      {
        while (*s != 0)
        {
          sub_08000644(*s++ - 0x20, x++, y, c);
          if (x > 0x1D)
            break;
        }
      }
    }
    }
  }
  return n;
}
