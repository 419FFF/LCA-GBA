#include "common.h"

inline int inline_fn(int arg0) { return arg0 + 1; }

s32 sub_080092FC(u8 *start, s32 unused, u8 *dst)
{
  u8 *src = start;
  u8 *p;
  s32 n;
  u32 b;
  u32 c;
  u32 d;
  u32 e;
  u32 o;
  if (src != NULL)
  {
    while (1)
    {
      b = *src;
      o = b;
      src++;
      if (!(b & 0x80))
      {
        c = *(src++);
        n = b & 3;
        for (n--; n != (-1); n--) *(dst++) = *(src++);
        p = dst - ((((o & 0x60) << 3) + c) + 1);
        o &= 0x1C;
        n = (o >> 2) + 2;
        do { if (o || n) *(dst++) = *(p++); else *(dst++) = *(p++); } while ((--n) != (-1));
        continue;
      }
      if (!(b & 0x40))
      {
        c = *(src++);
        d = *(src++);
        n = c >> 6;
        for (n--; n != (-1); n--) *(dst++) = *(src++);
        p = dst - inline_fn(((c & 0x3F) << 8) + d);
        n = (o & 0x3F) + 3;
        do { *(dst++) = *(p++); } while ((--n) != (-1));
        continue;
      }
      if (!(b & 0x20))
      {
        c = *(src++);
        d = *(src++);
        e = *(src++);
        n = b & 3;
        for (n--; n != (-1); n--) *(dst++) = *(src++);
        p = dst - (((((((o & 0x10) << 24) >> 28) << 16) + (c << 8)) + d) + 1);
        n = (((o & 0xC) << 6) + e) + 4;
        do { *(dst++) = *(p++); } while ((--n) != (-1));
        continue;
      }
      b &= 0x1F;
      if ((u32)(n = b * 4 + 4) <= 0x70)
      {
        for (n--; n != (-1); n--) *(dst++) = *(src++);
        continue;
      }
      n = o & 3;
      for (n--; n != (-1); n--) *(dst++) = *(src++);
      do { b = 0; } while (0);
      break;
    }
  }
  return src - start;
}
