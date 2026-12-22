#include "common.h"

struct Oam {
  u32 y:8; u32 affineMode:2; u32 objMode:2; u32 mosaic:1; u32 bpp:1; u32 shape:2;
  u32 x:9; u32 matrixNum:5; u32 size:2;
  u16 tileNum:10; u16 priority:2; u16 paletteNum:4;
  u16 affineParam;
};
struct Attr { u32 all; };
struct Obj {
  u8 p0[0xC]; s32 x; s32 y; u8 p14[0x54]; u32 attr; u8 p6c[0x60]; s32 gfx; u8 pd0[0x40];
  u8 angle; u8 p111; s16 scale; u8 p114[0xE]; u8 priority; u8 p123[5]; u8 palette; u8 p129[0xA];
  u8 affine; u8 p134[4]; u8 flags;
};
struct Entry { u32 unk; struct Obj *obj; };
struct Off { s32 x; s32 y; };
struct Cam { u8 p0[0x38]; s32 x; s32 y; u8 p40[8]; struct Off off; };
struct Copy { u32 src; u16 size; };
struct Mtx { u16 pa, pb, pc, pd; };
extern s32 sub_0800ABD0(s32 *);
extern u8 sub_0800AC14(s32 *);
extern u16 sub_0800AC20(s32 *);
extern struct Cam *D_03000A18;
extern u16 D_030032B6;
extern u16 D_03003D1C;
extern u16 D_03003D22;
extern struct Copy *D_030032C4;
extern struct Mtx D_030032D4[];
extern s16 D_0801F058[];
extern s16 D_0801F258[];
void sub_08003FBC(struct Oam *oam, struct Entry *list, u16 count)
{
  struct Oam *dst = oam;
  u16 i;
  for (i = 0; i < count; i++)
  {
    struct Obj *obj = list[i].obj;
    s32 cur;
    struct Attr attr;
    s32 n;
    u32 w, h;
    struct Off off;
    cur = obj->gfx;
    n = sub_0800ABD0(&cur);
    w = sub_0800AC20(&cur);
    h = sub_0800AC20(&cur);
    if (obj->flags & 4)
    {
      off.x = 0;
      off.y = 0;
    }
    else
    {
      off = D_03000A18->off;
    }
    off.x = 0;
    off.y = 0;
    while (--n != -1)
    {
      attr.all = obj->attr | sub_0800ABD0(&cur);
      if (D_03003D22 > 0x400 || D_030032B6 > 0x7F)
        break;
      *dst = *(struct Oam *)&attr;
      dst->x = obj->x - D_03000A18->x - off.x + sub_0800AC14(&cur);
      dst->y = obj->y - D_03000A18->y - off.y + sub_0800AC14(&cur);
      dst->paletteNum = obj->palette;
      dst->priority = obj->priority;
      dst->tileNum = D_03003D22;
      {
        u16 sz = sub_0800AC20(&cur);
        D_030032C4[D_030032B6].src = cur;
        D_030032C4[D_030032B6].size = sz;
        cur += sz;
        D_03003D22 += sz >> 5;
      }
      if (obj->affine)
      {
        if (D_03003D1C <= 0x1F)
        {
          u16 a = (D_0801F258[obj->angle] * obj->scale) >> 8;
          u16 b = (D_0801F058[obj->angle] * obj->scale) >> 8;
          dst->x -= w >> 1;
          dst->y -= h >> 1;
          *(u32 *)dst = (*(u32 *)dst & 0xC1FFFFFF) | (D_03003D1C << 25);
          ((struct Mtx *)(D_03003D1C * 8 + (u32)D_030032D4))->pa = a;
          D_030032D4[D_03003D1C].pb = b;
          D_030032D4[D_03003D1C].pc = -b;
          D_030032D4[D_03003D1C].pd = a;
          D_03003D1C++;
        }
        else
        {
          attr.all &= ~0x300;
          *dst = *(struct Oam *)&attr;
        }
      }
      dst++;
      D_030032B6++;
    }
  }
}
