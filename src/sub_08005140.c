#include "common.h"

struct P { s32 x; s32 y; s32 z; };
extern s32 sub_080193AC(s32, s32);
extern u16 sub_0801934C(s16, s16);
void sub_08005140(u8 *o, struct P *t)
{
  struct P d, v;
  struct P *vp;
  s32 dist, a, b, r, dx, dz;
  d.x = (dx = (t->x - *(s32 *)(o+0x20)) << 8);
  d.z = (dz = (t->z - *(s32 *)(o+0x28)) << 8);
  a = *(s32 *)(o+0x20) - t->x;
  if (a < 0) a = -a;
  b = *(s32 *)(o+0x28) - t->z;
  if (b < 0) b = -b;
  dist = a + b;
  vp = &v;
  vp->x = sub_080193AC(dx, dist);
  vp->z = sub_080193AC(dz, dist);
  r = (0x16000 - sub_0801934C(vp->x, vp->z)) & 0xFFFF;
  r /= 0x4000;
  *(s8 *)(o+0x13E) = r;
  *(s32 *)(o+0x44) = (vp->x * *(s32 *)(o+0x74)) / 256;
  *(s32 *)(o+0x4C) = (vp->z * *(s32 *)(o+0x74)) / 256;
}
