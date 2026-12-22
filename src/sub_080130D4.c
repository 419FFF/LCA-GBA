#include "common.h"

typedef struct {
  u8 pad0[24]; s32 x18; s32 x1c; s32 x20; s32 x24; u8 pad28[112 - 40]; s32 x70;
  u8 pad74[256 - 116]; u16 x100; u8 pad102[296 - 258]; u8 x128; u8 pad129[302 - 297];
  u8 x12E; u8 pad12F[318 - 303]; u8 x13E;
} Obj;
typedef struct { u8 pad[302]; u8 x12E; u8 pad2[342 - 303]; u8 arr[1]; } Glob;
typedef struct { u16 a; u16 b; u16 c[4]; } Ent;
extern u8 D_03005F92;
extern s8 D_03005F93;
extern u16 D_030009D0;
extern Glob *D_03000A18;
extern s32 D_0300410C;
extern u8 D_03005F98[];
extern Ent D_08033C5C[];
extern u16 D_08033CB6[];
extern void sub_08003474(void *);
extern void sub_0800431C(void *, u16, u8);
extern void sub_0801835C(u16, s32, s32);

void sub_080130D4(Obj *o)
{
  if (((o->x18 - o->x24) << 8) < 0)
    o->x18 = 0x60;
  else
    o->x18 = 0x60;
  if (D_03005F92 == 0)
  {
    if (D_03005F93 == o->x100)
    {
      if (D_030009D0 & 0x40)
      {
        o->x70++;
        if (o->x70 > 4)
          o->x70 = 0;
        sub_0801835C(D_08033CB6[o->x70], 0x3F, 0);
      }
      if (D_030009D0 & 0x80)
      {
        o->x70--;
        if (o->x70 < 0)
          o->x70 = 4;
        sub_0801835C(D_08033CB6[o->x70], 0x3F, 0);
      }
      o->x13E = D_03000A18->x12E;
      o->x12E = 0;
    }
    else
    {
      o->x13E = 4;
      o->x12E = 15;
    }
  }
  else
  {
    o->x13E = 4;
  }
  sub_0800431C(o, D_08033C5C[o->x70].a, o->x12E);
  D_03000A18->arr[o->x100] = D_08033C5C[o->x70].b;
  o->x128 = o->x70;
  if (o->x70 == 4)
    o->x128 = 1;
  if (D_0300410C != (s32)D_03005F98)
    sub_08003474(o);
}
