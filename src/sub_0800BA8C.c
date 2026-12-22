#include "common.h"

typedef struct A { u8 p0[0x2C]; s32 f2C; } A;
typedef struct G {
  u8 p0[8]; u32 f8; u32 fC; u8 p1[0x1A - 0x10]; u8 c1A; u8 p2[0x30 - 0x1B];
  u16 w30; u16 w32; u8 p3[0x48 - 0x34]; s32 f48; s32 f4C; u8 p4[0x132 - 0x50]; u8 c132;
} G;
extern A *D_030001C8;
extern G *D_03000A18;
extern s32 D_030009D8;
extern s32 D_03005ED8;
extern s16 D_0801F058[];
double __floatsidf(u16);
double sub_08019B84(double, double);
u16 sub_08019444(double);

void sub_0800BA8C(void)
{
  G *g;
  D_03005ED8 = D_030001C8->f2C / 32;
  if (((u32) D_03005ED8) > 2) D_03005ED8 = 2;
  if (D_03000A18->f8 & 0x80) {
    D_03000A18->c132 = 1;
    D_03000A18->f8 &= ~0x80;
  }
  if (D_03000A18->c132 != 0) D_03000A18->c1A = 4;
  if (D_030001C8->f2C > 0x60) D_030001C8->f2C = 0x60;
  if (!(D_03000A18->fC & 0x40)) {
    if ((0 < D_030001C8->f2C) && (!(D_030009D8 & 0x1F))) D_030001C8->f2C--;
  }
  g = D_03000A18;
  if (g->w30 != 0) {
    u16 w = g->w30;
    s32 hi = w >> 8;
    s16 *t = D_0801F058;
    g->f4C = (t[g->w32 & 0xFF] * hi) / 256;
    g->w32 += 0x20;
    g->w32 &= 0xFF;
    g->w30 = sub_08019444(sub_08019B84(sub_08019B84(__floatsidf(w), 243.2), 0.00390625));
  } else {
    g->f48 = g->f4C = 0;
  }
}
