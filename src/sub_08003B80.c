#include "common.h"

typedef struct { u8 x; u8 y; } Off;
typedef struct { s32 a; s32 b; s32 c; } V3;
typedef struct { s32 x0; s32 y0; s32 x1; s32 y1; } Rect;
typedef struct Ob Ob;
struct Ob {
  u8 pad0[0xC];
  s32 x;
  s32 y;
  u8 pad14[0xC];
  V3 pos;
  u8 pad2C[0x38];
  u32 unk64;
  u8 pad68[0x34];
  Ob *unk9C;
  u8 padA0[0xC];
  Ob *next;
  u8 padB0[0xC];
  Off *unkBC;
  u8 padC0[0x10];
  s32 unkD0;
  u8 padD4[4];
  void (*unkD8)(Ob *);
  void (*unkDC)(Ob *);
  void (*unkE0)(Ob *);
  s32 unkE4;
  u8 padE8[0x2A];
  u16 unk112;
  u8 pad114[0x10];
  u8 unk124;
  u8 pad125[2];
  u8 unk127;
  u8 pad128[0xB];
  u8 unk133;
  u8 pad134[4];
  u8 unk138;
};
typedef struct { u8 pad0[0x28]; s32 unk28; s32 unk2C; u8 pad30[8]; s32 unk38; s32 unk3C; } Cam;
typedef struct {
  u8 pad0[8];
  u32 unk8;
  u32 unkC;
  u8 pad10[0xA];
  u8 unk1A;
  u8 pad1B;
  u8 unk1C;
  u8 unk1D;
  u8 pad1E[0x16];
  u16 unk34;
  u8 pad36[2];
  s32 unk38;
  s32 unk3C;
} Gm;
typedef struct { u32 a; Ob *ob; } Ent;
typedef struct { u8 pad0[0x18C]; s32 unk18C; u8 pad190[0x34]; s32 unk1C4; } Unk1C4;
extern Cam *D_030001C8;
extern Gm *D_03000A18;
extern Ob *D_030032BC;
extern Ob *D_030032B8;
extern u16 D_030032B6;
extern u16 D_03003D1E;
extern u16 D_03003D20;
extern Rect D_03003D24;
extern Ent *D_030032CC;
extern Ent *D_030032C8;
extern Unk1C4 *D_030001C4;
extern void sub_08002F44(s32);
extern void sub_08003020(void);
extern void sub_08003AE0(void);
extern void sub_0800441C(Ob *);
extern void sub_080045C4(Ob *);
extern void sub_0800F76C(void);
extern void sub_08011644(void *);

static inline void Project(Ob *o)
{
  V3 v = o->pos;
  s32 a = v.a;
  o->x = (v.c + a) * 2;
  o->y = (v.a - v.c) + v.b;
  o->x >>= 8;
  o->y >>= 8;
  if (o->unkBC)
  {
    o->x -= o->unkBC->x;
    o->y -= o->unkBC->y;
  }
}

static inline void CheckVisible(Ob *o)
{
  if (o->x >= D_03003D24.x0 && o->x <= D_03003D24.x1 && o->y >= D_03003D24.y0 && o->y <= D_03003D24.y1)
  {
    D_030032C8[D_03003D1E++].ob = o;
    o->unk64 |= 0x10;
  }
  else
    o->unk64 &= ~0x10;
}

void sub_08003B80(void)
{
  s32 saved = D_030001C8->unk38;
  Ob *o = D_030032BC;
  D_030032B6 = D_03003D1E = D_03003D20 = D_030001C8->unk38 = 0;
  while (o != 0)
  {
    D_030032B8 = o;
    if (o->unk138 & 4)
    {
      if (!(D_03000A18->unkC & 8))
      {
        if (o->unkD8)
          o->unkD8(o);
        if (o->unkE4)
          sub_08011644(&o->unkE4);
      }
      if (o->unkBC)
      {
        o->x = o->pos.a - o->unkBC->x + D_03000A18->unk38;
        o->y = o->pos.b - o->unkBC->y + D_03000A18->unk3C;
      }
      else
      {
        o->x = o->pos.a + D_03000A18->unk38;
        o->y = o->pos.b + D_03000A18->unk3C;
      }
      if (o->unkD0)
      {
        sub_0800441C(o);
        D_030032CC[D_03003D20++].ob = o;
      }
    }
    else
    {
      if (!(D_03000A18->unkC & 8))
      {
        if (o->unkDC)
          o->unkDC(o);
        if (o->unkD8)
          o->unkD8(o);
        if (o->unkE0)
          o->unkE0(o);
        sub_080045C4(o);
        if (o->unkE4)
          sub_08011644(&o->unkE4);
      }
      else if (o->unk133)
        o->unk112 = 0x100;
      Project(o);
      if (o->unkD0)
      {
        sub_0800441C(o);
        CheckVisible(o);
        if (o->unk9C && o->unk9C->unkD0)
        {
          Project(o->unk9C);
          CheckVisible(o->unk9C);
        }
      }
    }
    o->unk124 = 0;
    o->unk127 = 0;
    o = o->next;
  }
  sub_08003AE0();
  if (D_03000A18->unk1A == 1)
  {
    if (D_030001C4->unk18C != 0)
    {
      if (D_03000A18->unk1C == D_03000A18->unk1D)
      {
        sub_08002F44(7);
        D_03000A18->unk1D = 7;
      }
    }
    else if (D_03000A18->unk1C != D_03000A18->unk1D)
    {
      sub_08002F44(D_03000A18->unk1C);
      D_03000A18->unk1D = D_03000A18->unk1C;
    }
  }
  if (D_030001C8->unk38 > saved + 4)
    D_030001C8->unk2C += 5;
  D_030001C8->unk28 = D_03003D1E;
  if ((D_03000A18->unkC & 0x210) == 0x200 && D_03000A18->unk34 == 0 && !(D_03000A18->unk8 & 0x100))
  {
    if (D_03000A18->unk1A == 1 && !(D_03000A18->unkC & 8))
      sub_08003020();
    if (D_030001C4->unk1C4 != 0)
      D_030001C4->unk1C4 = 0;
    if (D_03000A18->unk8 & 0x40)
      sub_0800F76C();
  }
}
