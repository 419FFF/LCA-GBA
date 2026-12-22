#include "common.h"

typedef struct P P;
struct P {
  u8 p0[0x20]; s32 x; s32 y; s32 p28; s32 vx; s32 vy; u8 p34[0x1C]; s32 unk50; s32 unk54;
  u8 p58[0x10]; u32 flags; s32 unk6C; u32 state; u8 p74[0x48]; u8 *unkBC; u8 pC0[0x10]; u8 *unkD0;
  u8 pD4[0x2C]; u16 unk100; u16 unk102; u8 p104[0xA]; s16 unk10E; u16 unk110; u16 unk112;
  u8 p114[0x13]; u8 unk127; u8 unk128; u8 p129[3]; vu8 unk12C; u8 p12D[6]; u8 unk133; u8 p134[0xA]; s8 dir;
};
typedef struct { P *obj; u16 *anim; } Ref;
extern u8 *D_03000A18;
extern u8 *D_030001C8;
extern u16 D_03003FFA;
extern u8 D_03004002;
extern u8 D_03004005;
extern u8 D_03004006;
extern u8 D_03004008;
extern u8 D_03004009;
extern s16 D_03004010;
extern u16 D_03004012;
extern u16 D_03004016;
extern u16 D_03004018;
extern u16 D_0300402C;
extern P *D_03004030;
extern P *D_03004038;
extern P *D_0300403C;
extern Ref D_03004044[];
extern u16 D_03004074;
extern s16 D_0801F058[];
extern void sub_08003474(P *);
extern void sub_0800431C(P *, int, int);
extern u16 sub_0800AC20(u8 **);
extern void sub_0800FF9C(P *);
extern void sub_08010348(P *);
extern void sub_0801835C(int, int, int);
extern u32 sub_08019558(u32, u32);
extern f64 __floatsidf(s32);
extern f64 __muldf3(f64, f64);
extern s32 sub_0801A324(f64);

static inline u8 Odd(u8 **c) { u16 v; sub_0800AC20(c); v = sub_0800AC20(c); if (v & 1) return 1; return 0; }

static inline void Reset(u16 *n, u8 *f) { *f = 0; *n = 0; }

#define WAVE(i, amp) ((D_0801F058[i] * (amp)) >> 8)

static inline void Finish(P *p)
{
  u16 i;
  if (p->unk54) {
    for (i = 0; i < D_03004074; i++)
      sub_0800431C(D_03004044[i].obj, *D_03004044[i].anim, 0x19);
    D_03004005 = 1;
    sub_0801835C(0x37, 0x3F, 0);
    D_03004018 = D_03004016;
  }
  sub_08003474(p);
}

void sub_08010458(P *p)
{
  if (!(*(u32 *)(D_03000A18 + 0xC) & 0x10))
    sub_08003474(p);
  if (D_03004006)
    return;
  switch (p->state) {
  case 0:
    if (p->unk127) {
      u8 *base = p->unkD0;
      u8 *cur;
      base += (p->unk12C * 8 + 0x28) * p->dir;
      p->unkBC = base + p->unk12C * 8;
      cur = base + (p->unk102 >> 8) * 8;
      if (Odd(&cur)) {
        p->x = 0x100;
        p->vx = -0x200;
      } else {
        p->x = -0x10;
        p->vx = 0x200;
      }
    }
    p->unk112 = 0x100;
    p->unk110 = D_03004009 * (p->vx / 256);
    if (p->vx < 0 && p->x <= 0x78) {
      p->state = 4;
      p->x = 0x78;
      p->y = 0x74;
    } else if (p->vx >= 0 && p->x > 0x77) {
      p->state = 4;
      p->x = 0x78;
      p->y = 0x74;
    }
    if (p->state == 4) {
      p->unk100 = 0x22;
      if (D_0300403C)
        p->unk100 = D_0300403C->unk100;
      else
        D_0300403C = p;
      sub_0800FF9C(p);
    } else {
      p->y = 0x74 - WAVE(D_03004008, 16);
      p->x += p->vx >> 8;
    }
    break;
  case 4:
    p->unk110 = 0;
    if (--p->unk100 == 0xFFFF) {
      p->state = 2;
      if (D_03004010 != 0 && p->unk50 != D_0300402C)
        D_03004010--;
      p->vx = -p->vx;
      D_0300403C = 0;
    }
    sub_08010348(p);
    if (p->state == 8) {
      s32 n = D_03004012 + 1;
      D_03004012 = n;
      D_03004010++;
      D_03003FFA++;
      if ((u16)n >= (u8)sub_08019558(D_03004030->unk12C, 5)) {
        D_03004002 = 1;
        D_03004012 = 0;
      }
    }
    if (p->state == 16) {
      if (D_03004010 != 0 && p->unk50 != D_0300402C)
        D_03004010--;
    }
    break;
  case 2: {
    s32 y;
    if (p->unk50 != D_0300402C)
      Reset(&D_03004012, &D_03004002);
    p->x += p->vx >> 8;
    y = p->y + (p->vy >> 8);
    p->y = y;
    p->vy = sub_0801A324(__muldf3(__floatsidf(p->vy), 51.2));
    if (y > 0xAF)
      Finish(p);
    break;
  }
  case 8: {
    int a;
    D_0300403C = 0;
    sub_0800431C(D_03004038, 0xDB, 0);
    p->unk128 = 6;
    p->unk133 = 1;
    p->flags |= 0x300;
    a = p->unk110;
    a += 10;
    a &= 0xFF;
    p->unk110 = a;
    p->unk112 = 0x100 - WAVE(*(vu16 *)&p->unk10E & 0xFF, 64);
    p->unk10E += 8;
    if (p->unk10E > 0xFE) {
      Finish(p);
    }
    *(s32 *)(D_030001C8 + 0x2C) += 10;
    break;
  }
  case 16: {
    s32 y;
    if (p->unk50 != D_0300402C) {
      Reset(&D_03004012, &D_03004002);
      if (!p->unk6C) {
        sub_0801835C(0x39, 0x3F, 0);
        p->unk6C = 1;
      }
    }
    p->unk133 = 1;
    p->flags |= 0x300;
    p->unk112 = WAVE((u8)p->unk10E, 64) + 0x100;
    if (p->unk10E <= 0x80)
      p->unk10E += 8;
    y = p->y + (p->vy >> 8);
    p->y = y;
    p->vy = sub_0801A324(__muldf3(__floatsidf(p->vy), 51.2));
    if (y > 0xAF)
      Finish(p);
    break;
  }
  }
}
