#include "common.h"

struct O_5E64 {
  u8 pad0[0x14]; s32 x, y, z; u8 pad20[0x24]; s32 vx, vy, vz; u8 pad50[0x14]; u32 flags; u8 pad68[8]; s32 f70;
  u8 pad74[0x64]; s32 fD8; u8 padDC[0x3C]; s16 timer; u8 pad11A[0xB]; u8 f125; s8 f126; u8 pad127[8]; u8 f12F;
  u8 pad130[0xD]; u8 state;
};
extern void sub_0800431C(struct O_5E64 *, s32, s32);
extern s32 sub_0801A324(double);
void sub_08005E64(struct O_5E64 *o)
{
  if (o->flags & 0x2000000)
  {
    switch (o->state)
    {
      case 0: sub_0800431C(o, 4, 0); break;
      case 1: sub_0800431C(o, 0x17, 0); break;
      case 2: sub_0800431C(o, 0x52, 0); break;
      case 3: sub_0800431C(o, 0x1B9, 0); break;
      case 4: sub_0800431C(o, 0x1BA, 0); break;
    }
    if (o->timer <= 0)
    {
      if (o->flags & 0x200)
      {
        o->flags &= ~0x200;
        o->timer = 1;
      }
      else
        o->f125 = 0;
    }
  }
  if (o->f12F != 0 && o->f126 <= 0)
    o->fD8 = o->f70;
  o->x += o->vx;
  o->y += o->vy;
  o->z += o->vz;
  if (o->flags & 0x10000)
    o->vy = sub_0801A324(o->vy * 51.2);
}
