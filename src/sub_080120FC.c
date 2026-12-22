#include "common.h"

struct V { s32 x, y, z; };
struct B { u8 pad[0x10]; s32 w; s32 h; };
struct O2 { u8 pad[0xC]; s32 x; s32 y; };
struct O { u8 pad[0x38]; s32 x; s32 y; u8 pad2[0x1B0-0x40]; struct O2 *o2; };
extern struct O *D_03000A18;
extern struct B *D_03003D3C;
extern u8 D_03005EE9;

void sub_080120FC(void)
{
  struct V lim, cur, tgt, v;
  struct O2 *o2 = D_03000A18->o2;
  lim.x = 3;
  lim.y = 2;
  cur.x = D_03000A18->x;
  cur.y = D_03000A18->y;
  tgt.x = o2->x - 0x68;
  tgt.y = o2->y - 0x38;
  v.x = tgt.x - cur.x;
  v.y = tgt.y - cur.y;
  v.x = v.x > lim.x ? lim.x : (v.x >= -lim.x ? v.x : -lim.x);
  v.y = v.y > lim.y ? lim.y : (v.y >= -lim.y ? v.y : -lim.x);
  D_03000A18->x += v.x;
  D_03000A18->y += v.y;
  if (D_03000A18->x < 0) { v.x = 0; D_03000A18->x = 0; }
  if (D_03000A18->y < 0) { v.y = 0; D_03000A18->y = 0; }
  if (D_03000A18->x > (D_03003D3C->w - 0x20) * 8) { D_03000A18->x = (D_03003D3C->w - 0x20) * 8; v.x = 0; }
  if (D_03000A18->y > (D_03003D3C->h - 0x14) * 8) { D_03000A18->y = (D_03003D3C->h - 0x14) * 8; v.y = 0; }
  if (v.x == 0 && v.y == 0) D_03005EE9 = 1;
  else D_03005EE9 = 0;
}
