#include "common.h"

typedef struct 
{
  s32 x;
  s32 y;
  s32 z;
} V3;
struct G
{
  u8 pad[0x100];
  V3 *p100;
  V3 *p104;
};
struct O
{
  u8 pad[0x20];
  V3 pos;
  u8 pad2[0x13E - 0x2C];
  u8 f13E;
};
struct H
{
  s32 a;
  struct O *b;
};
extern struct G *D_03000A18;
extern struct H D_03000A1C;
V3 *sub_0800C564(V3 *out, struct O *o)
{
  V3 pos;
  V3 cur;
  s32 dx;
  s32 dz;
  s32 t;
  s32 a;
  o->f13E = 3;
  a = D_03000A1C.a;
  t = a ^ ((s32) o);
  if (((-t) | t) >= 0)
  {
    cur = *D_03000A18->p104;
    pos = D_03000A1C.b->pos;
    dx = pos.x - cur.x;
    if (dx < 0)
    {
      dx = -dx;
    }
    dz = pos.z - cur.z;
    if (dz < 0)
    {
      dz = -dz;
    }
    if (!(((u32) (dx + dz)) <= 0x2000))
    {
      *out = cur;
    }
    else
    {
      *out = *D_03000A18->p100;
    }
  }
  else
  {
    cur = *D_03000A18->p100;
    pos = ((struct O *) a)->pos;
    dx = pos.x - cur.x;
    if (dx < 0)
    {
      dx = -dx;
    }
    dz = pos.z - cur.z;
    if (dz < 0)
    {
      dz = -dz;
    }
    if (((u32) (dx + dz)) > 0x2000)
    {
      *out = cur;
    }
    else
    {
      *out = *D_03000A18->p104;
    }
  }
  return out;
}
