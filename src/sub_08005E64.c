#include "common.h"

struct Actor {
  u8 pad0[0x14]; s32 x, y, z; u8 pad20[0x24]; s32 vx, vy, vz; u8 pad50[0x14]; u32 flags; u8 pad68[8]; s32 f70;
  u8 pad74[0x64]; s32 fD8; u8 padDC[0x3C]; s16 timer; u8 pad11A[0xB]; u8 f125; s8 f126; u8 pad127[8]; u8 f12F;
  u8 pad130[0xD]; u8 type;
};
extern void sub_0800431C(struct Actor *, s32, s32);
extern s32 sub_0801A324(double);
// Per-frame actor update: restores the type's default animation when flagged, then applies velocity to position.
void sub_08005E64(struct Actor *actor)
{
  if (actor->flags & 0x2000000)
  {
    switch (actor->type)
    {
      case 0: sub_0800431C(actor, 4, 0); break;
      case 1: sub_0800431C(actor, 0x17, 0); break;
      case 2: sub_0800431C(actor, 0x52, 0); break;
      case 3: sub_0800431C(actor, 0x1B9, 0); break;
      case 4: sub_0800431C(actor, 0x1BA, 0); break;
    }
    if (actor->timer <= 0)
    {
      if (actor->flags & 0x200)
      {
        actor->flags &= ~0x200;
        actor->timer = 1;
      }
      else
        actor->f125 = 0;
    }
  }
  if (actor->f12F != 0 && actor->f126 <= 0)
    actor->fD8 = actor->f70;
  actor->x += actor->vx;
  actor->y += actor->vy;
  actor->z += actor->vz;
  if (actor->flags & 0x10000)
    actor->vy = sub_0801A324(actor->vy * 51.2);
}
