#include "common.h"

typedef struct { u8 p0[18]; u8 x12; } G;
typedef struct {
  u8 p0[20]; s32 x14; s32 x18; s32 x1c; s32 x20; s32 x24; s32 x28; s32 x2c; s32 x30;
  u8 p34[258 - 52]; s16 x102; u8 p104[292 - 260]; u8 x124; u8 p125[296 - 293]; u8 x128;
  u8 p129[300 - 297]; u8 x12c; u8 p12d[312 - 301]; u8 x138;
} Obj;
extern G *D_03000A18;
extern Obj *D_03004314[];
extern u8 D_0300652C;
extern u8 sub_08000DC8(void);
extern Obj *sub_08003528(s32);
extern void sub_0800431C(Obj *, u16, s32);
extern void sub_08004924(Obj *, void *);
extern void sub_0801561C(void);
extern void sub_0801564C(void);
extern u32 sub_080195D0(u8, u8);

void sub_080153BC(u16 arg)
{
  u16 i;
  Obj *o;

  for (i = 0; i < 8; i++)
  {
    o = sub_08003528(0);
    if (D_03000A18->x12 == 3)
    {
      o->x20 = o->x14 = sub_08000DC8();
      o->x24 = o->x18 = sub_08000DC8();
      o->x2c = (u8)sub_080195D0(sub_08000DC8(), 3) + 1;
      o->x30 = sub_08000DC8() % 2 + 1;
      sub_08004924(o, sub_0801564C);
      sub_0800431C(o, arg, 10);
    }
    if (D_03000A18->x12 == 2)
    {
      o->x20 = o->x14 = sub_08000DC8();
      o->x24 = o->x18 = sub_08000DC8();
      sub_08000DC8();
      o->x2c = 1;
      o->x30 = sub_08000DC8() % 2 + 1;
      sub_08004924(o, sub_0801564C);
      sub_0800431C(o, arg, 0);
    }
    if (D_03000A18->x12 == 1)
    {
      o->x20 = o->x14 = sub_08000DC8();
      o->x24 = o->x18 = sub_08000DC8();
      sub_08004924(o, sub_0801561C);
      sub_0800431C(o, arg, 10);
    }
    {
      s32 r = ((s32 (*)(void))sub_08000DC8)();
      u8 *p = &o->x12c;
      o->x102 = sub_080195D0(r, *p) << 8;
    }
    o->x128 = 13;
    o->x138 = 4 | o->x138;
    D_03004314[i] = o;
  }
  D_0300652C = 1;
}
