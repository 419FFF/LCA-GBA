#include "common.h"

struct Big { u8 pad[0x10]; s32 wds; u32 x[1]; };
typedef union { double d; u32 w[2]; u64 u; } U;
extern s32 sub_0801E078(u32);
u64 sub_0801E588(struct Big *a, s32 *e)
{
  u32 *xa, *xa0, w, y, z;
  s32 k;
  U d;
  xa0 = a->x;
  xa = xa0 + a->wds;
  y = *--xa;
  k = sub_0801E078(y);
  *e = 32 - k;
  if (k < 11)
  {
    d.w[0] = 0x3FF00000 | (y >> (11 - k));
    w = xa > xa0 ? *--xa : 0;
    d.w[1] = (y << (21 + k)) | (w >> (11 - k));
  }
  else
  {
    z = xa > xa0 ? *--xa : 0;
    if (k -= 11)
    {
      d.w[0] = 0x3FF00000 | (y << k) | (z >> (32 - k));
      y = xa > xa0 ? *--xa : 0;
      d.w[1] = (z << k) | (y >> (32 - k));
    }
    else
    {
      d.w[0] = 0x3FF00000 | y;
      d.w[1] = z;
    }
  }
  return d.u;
}
