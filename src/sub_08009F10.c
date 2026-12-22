#include "common.h"

extern u8 *D_03003E1C[];
extern u16 *D_03003D4C;
extern u16 *D_03003D50;
extern u16 *D_03003D44;
extern u16 *D_03003D48;

static inline u8 Read8(u8 **pp)
{
  u8 v = **pp;
  (*pp)++;
  return v;
}

void sub_08009F10(void)
{
  u8 i;
  for (i = 0; i < 2; i++)
  {
    u8 *p;
    u16 *a;
    u16 *b;
    u32 n;
    u8 j;
    p = D_03003E1C[i];
    if (p == 0) continue;
    if (i == 0) { a = D_03003D4C; b = D_03003D44; }
    else { a = D_03003D50; b = D_03003D48; }
    if (p == 0) continue;
    n = *((u32 *) p);
    p = p + 4;
    for (j = 0; j < n; j++)
    {
      s32 add = Read8(&p);
      s32 w = Read8(&p);
      s32 h = Read8(&p);
      s32 wrap = Read8(&p);
      u16 base = *((u16 *) p);
      u16 t = *((u16 *) (p + ((a[j] >> 8) * 4)));
      s32 y;
      s32 x;
      for (y = 0; y < h; y++)
        for (x = 0; x < w; x++)
        {
          u16 k = (y << 5) + x;
          b[base + k] = t + k;
        }
      a[j] += add;
      if (a[j] >= (wrap << 8)) a[j] = a[j] - (wrap << 8);
      p += wrap * 4;
    }
  }
}
