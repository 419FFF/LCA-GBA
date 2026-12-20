#include "common.h"

typedef struct { s32 x; s32 y; s32 z; } Vec3;
typedef struct { u8 threshold; u8 id; } Params;
void sub_080116A4(void *, u8);
void sub_08008D8C(Params *arg)
{
  Vec3 a;
  Vec3 b;
  Params *p = arg;
  u8 *obj;
  s32 d;
  s32 e;
  s32 f;
  s32 g;
  if (*((u16 *) ((*((u8 **) 0x03000A18)) + 0x34)) != 0) { sub_080116A4((*((u8 **) 0x030032B8)) + 0xE4, arg->id); }
  obj = *((u8 **) 0x030032B8); a = *((Vec3 *) (obj + 0x20)); b = *((Vec3 *) ((*((u8 **) 0x03000A1C)) + 0x20)); d = b.x - a.x; if (d < 0) { d = -d; } e = b.y - a.y; if (e < 0) { e = -e; } d += e; f = b.z - a.z; if (f < 0) { f = -f; }
  g = d + f;
  if (g > (p->threshold << 8))
  {
    sub_080116A4(obj + 0xE4, p->id);
  }
}
