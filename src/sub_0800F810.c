#include "common.h"

typedef struct { u8 pad0[0x38]; s32 sx; s32 sy; } G;
typedef struct { u8 pad0[0x0C]; s32 x; s32 y; u8 pad14[0x18]; s32 field2c; u8 pad30[4]; s32 field34; } S0;
extern G *D_03000A18;
void sub_0800F810(S0 *p)
{
  G *g = D_03000A18;
  struct { s32 x, y; } lo, hi;
  hi.x = lo.x = p->x - g->sx;
  hi.y = lo.y = p->y - g->sy;
  if (lo.x <= 0) { p->field34 = 0; p->field2c = 0; }
  if (hi.x > 0xef) { p->field34 = 0; p->field2c = 0; }
  if (lo.y <= 0) { p->field34 = 0; p->field2c = 0; }
  if (hi.y > 0x9f) { p->field34 = 0; p->field2c = 0; }
}
