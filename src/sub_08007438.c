#include "common.h"

typedef struct
{
  u8 p0[0x68]; u32 f68; u8 p1[0xDC - 0x6C]; void *fDC; u8 p2[0x110 - 0xE0];
  u16 f110; u16 f112; u16 f114; u16 f116; u8 p3[0x128 - 0x118]; u8 f128; u8 p4[0x133 - 0x129]; u8 f133;
} G;
extern G *D_030032B8;
extern void sub_0800492C(G *, void *);
extern void sub_08005CE8(void);
extern void sub_08005DF4(void);
extern void sub_080064F8(void);

void sub_08007438(u8 *p)
{
  G *new_var;
  switch (p[0])
  {
    case 1:
      D_030032B8->f116 = p[1];
      D_030032B8->f133 = 1;
      D_030032B8->f68 |= 0x300;
      sub_0800492C(D_030032B8, sub_08005CE8);
      break;
    case 2:
      D_030032B8->f114 = p[1];
      D_030032B8->f112 = 0x100;
      D_030032B8->f133 = 1;
      D_030032B8->f68 |= 0x300;
      sub_0800492C(D_030032B8, sub_080064F8);
      break;
    case 3:
      D_030032B8->f114 = -p[1];
      D_030032B8->f112 = 0x100;
      D_030032B8->f133 = 1;
      D_030032B8->f68 |= 0x300;
      sub_0800492C(D_030032B8, sub_080064F8);
      break;
    case 4:
      if (D_030032B8->fDC != sub_08005DF4)
      {
        D_030032B8->f112 = D_030032B8->f128;
        D_030032B8->f114 = p[1];
        sub_0800492C(D_030032B8, sub_08005DF4);
      }
      break;
    case 0:
    default:
    {
      G *g = D_030032B8;
      g->f116 = 0;
      g->f114 = 0;
      g->f133 = 0;
      g = (new_var = D_030032B8);
      g->f110 = 0;
      g->f112 = 0;
      g->f68 &= ~0x300;
      sub_0800492C(g, 0);
      break;
    }
  }
}
