#include "common.h"

extern s32 sub_08019558(s32, s32);
extern s32 sub_080195D0(s32, s32);
typedef struct { s32 a, b, c; } V3;
typedef struct { u8 pad[4]; s32 t; u8 pad2[0x28]; s32 f30; } A;
typedef struct { u8 pad[0x1A]; u8 st; u8 pad2[8]; u8 f23; u8 pad3[0x38]; V3 v; } B;
typedef struct C {
  u8 pad[0x14]; V3 v14; V3 v20; u8 pad2[0x9C - 0x2C];
  u8 *f9c; u8 *fA0; u8 *fA4; u8 padB[0xBC - 0xA8]; u8 *fBC;
  u8 padC[0x102 - 0xC0]; u16 f102; u8 padD[0x10C - 0x104]; u16 f10c;
  u8 padE[0x118 - 0x10E]; u16 f118; u8 padF[0x12F - 0x11A]; u8 f12f; u8 f130;
} C;
extern void sub_0800D2B0(void *);
extern void sub_0800431C(void *, u16, s32);
extern void sub_0800947C(void *, void *, void *, u8 *);
extern void sub_0800CF78(void);
extern void sub_08002EEC(s32);
extern A *D_030001C8;
extern B *D_03000A18;
extern u32 D_030032B8;
void sub_0800CBF8(C *p)
{
  u32 saved = D_030032B8;
  A *a = D_030001C8;
  s32 t = a->t;
  s32 q = sub_080195D0(sub_080195D0(sub_08019558(t, 60), 60), 10);
  B *s = D_03000A18;
  u8 st = s->st;
  B **pp = &D_03000A18;
  if (st != 5)
  {
    a->t = t - q * 60;
    if (a->t <= 600)
    {
      s->st = 2;
      return;
    }
  }
  (*pp)->f23 = 1;
  p->v14 = (*pp)->v;
  p->v20 = p->v14;
  p->f130 = 0;
  p->f102 = 0;
  sub_0800D2B0(p);
  p->f12f = 1;
  p->f118 = 1;
  D_030001C8->f30 = 1;
  if (p->fA4)
    *((u32 *) (p->fA4 + 0xA0)) = 0;
  if (p->fA0)
    *((u32 *) (p->fA0 + 0xA4)) = 0;
  if (p->f9c)
    sub_0800431C(p->f9c, p->f10c, 0);
  sub_0800947C(p, &p->v20, &p->v14, p->fBC + 0x10);
  sub_0800CF78();
  (*pp)->f23 = 0;
  sub_08002EEC(1);
  D_030032B8 = saved;
}
