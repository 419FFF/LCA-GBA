#include "common.h"

typedef struct 
{
  s32 x;
  s32 y;
  s32 z;
} Vec3;
struct Level
{
  u8 pad[0x100];
  Vec3 *spotA;
  Vec3 *spotB;
};
struct Actor
{
  u8 pad[0x20];
  Vec3 pos;
  u8 pad2[0x13E - 0x2C];
  u8 direction;
};
struct ActorPair
{
  s32 first; /* a struct Actor *, held as an integer */
  struct Actor *second;
};
extern struct Level *D_03000A18; /* current level */
extern struct ActorPair D_03000A1C;

/* Turns one actor of the pair to direction 3 and returns in *out whichever of the level's two spots the other actor is not standing near. */
Vec3 *sub_0800C564(Vec3 *out, struct Actor *actor)
{
  Vec3 otherPos;
  Vec3 spot;
  s32 dx;
  s32 dz;
  s32 diff;
  s32 first;
  actor->direction = 3;
  first = D_03000A1C.first;
  diff = first ^ ((s32) actor);
  if (((-diff) | diff) >= 0)
  {
    spot = *D_03000A18->spotB;
    otherPos = D_03000A1C.second->pos;
    dx = otherPos.x - spot.x;
    if (dx < 0)
    {
      dx = -dx;
    }
    dz = otherPos.z - spot.z;
    if (dz < 0)
    {
      dz = -dz;
    }
    if (!(((u32) (dx + dz)) <= 0x2000))
    {
      *out = spot;
    }
    else
    {
      *out = *D_03000A18->spotA;
    }
  }
  else
  {
    spot = *D_03000A18->spotA;
    otherPos = ((struct Actor *) first)->pos;
    dx = otherPos.x - spot.x;
    if (dx < 0)
    {
      dx = -dx;
    }
    dz = otherPos.z - spot.z;
    if (dz < 0)
    {
      dz = -dz;
    }
    if (((u32) (dx + dz)) > 0x2000)
    {
      *out = spot;
    }
    else
    {
      *out = *D_03000A18->spotB;
    }
  }
  return out;
}
