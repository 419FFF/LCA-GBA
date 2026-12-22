#include "common.h"

typedef struct {
  u8 pad[0x20]; s32 f20; u8 pad1[0x106 - 0x24]; u16 f106; u8 pad2[0x128 - 0x108];
  u8 f128; u8 pad3[0x12E - 0x129]; u8 f12E; u8 pad4[0x13D - 0x12F]; u8 f13D;
} Ob;
typedef struct { u8 pad[0x131]; u8 f131; u8 pad2[0x15B - 0x132]; u8 f15B; } Gs;
typedef struct { Ob *p; u16 *q; } Ent;
extern Gs *D_03000A18;
extern Ent D_03004044[];
extern Ent D_0300406C;
extern u16 D_03004074;
extern u16 D_08031528[];
extern u16 D_08031536[];
extern u16 D_08031544[];
extern u16 D_08031552[];
extern u16 D_08031560[];
extern void sub_0800F95C(void);
extern void sub_0800FADC(void);
extern Ob *sub_0800F85C(s32, s32, u8, s32, s32);

#define ADD_ICON(tbl, n, m) \
  D_03004044[D_03004074].p = sub_0800F85C(x, y, 2, tbl[0], 0); \
  D_03004044[D_03004074].q = tbl; \
  D_03004044[D_03004074].p->f12E = 0x19; \
  D_03004044[D_03004074].p->f106 = n; \
  D_03004044[D_03004074].p->f13D = n; \
  D_03004044[D_03004074].p->f128 = m; \
  D_03004074++;

#define SET_CURSOR(tbl, n, m) \
  D_0300406C.p = sub_0800F85C(0x78, y, 2, tbl[0], 0); \
  D_0300406C.q = tbl; \
  D_0300406C.p->f128 = m; \
  D_0300406C.p->f13D = n;

void sub_0800FAE0(void)
{
  s16 x = 0;
  s16 y = 0x55;
  u16 i;

  D_03004074 = 0;
  sub_0800F95C();
  sub_0800FADC();
  if ((D_03000A18->f15B & 1) && D_03000A18->f131 != 0)
  {
    ADD_ICON(D_08031528, 0, 0)
  }
  if ((D_03000A18->f15B & 2) && D_03000A18->f131 != 1)
  {
    ADD_ICON(D_08031536, 1, 1)
  }
  if ((D_03000A18->f15B & 4) && D_03000A18->f131 != 2)
  {
    ADD_ICON(D_08031544, 2, 2)
  }
  if ((D_03000A18->f15B & 8) && D_03000A18->f131 != 3)
  {
    ADD_ICON(D_08031552, 3, 3)
  }
  if ((D_03000A18->f15B & 0x10) && D_03000A18->f131 != 4)
  {
    ADD_ICON(D_08031560, 4, 1)
  }
  switch (D_03000A18->f131)
  {
    case 0:
      SET_CURSOR(D_08031528, 0, 0)
      break;
    case 1:
      SET_CURSOR(D_08031536, 1, 1)
      break;
    case 2:
      SET_CURSOR(D_08031544, 2, 2)
      break;
    case 3:
      SET_CURSOR(D_08031552, 3, 3)
      break;
    case 4:
      SET_CURSOR(D_08031560, 4, 1)
      break;
  }
  D_0300406C.p->f12E = 0x19;
  x = -(D_03004074 / 2);
  for (i = 0; i < D_03004074; i++)
  {
    if (x != 0)
    {
      D_03004044[i].p->f20 = x * 32 + 0x78;
      x++;
    }
    else
    {
      D_03004044[i].p->f20 = 0x98;
      x = 2;
    }
  }
}
