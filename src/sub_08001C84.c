#include "common.h"

typedef struct 
{
  s32 f0;
  s32 f4;
  s32 f8;
  s32 fC;
  s32 f10;
  u8 pad[0x34 - 0x14];
} Ent;
typedef struct 
{
  u16 x0;
  u8 pad2[0x13 - 2];
  u8 x13;
  u8 pad14[3];
  u8 x17;
  u8 x18;
  u8 pad19;
  u8 x1A;
  u8 x1B;
  u8 pad1C[4];
  u8 x20;
  u8 pad21[0x38 - 0x21];
  s32 x38;
  s32 x3C;
  u8 pad40[0x84 - 0x40];
  Ent e[1];
} G;
extern G *D_03000A18;
extern void (*D_030009DC)(void);
extern u8 D_030001CC[];
extern s32 D_0300410C;
extern u8 D_03005F94;
extern u8 D_03004110;
extern u8 D_030032AC;
extern u8 D_080311B8[];
extern vu16 D_04000006;
extern void sub_08000D10(s32);
extern void sub_08000DFC(s32, void *);
extern void sub_08002E70(void);
extern void sub_08003818(void);
extern void sub_08003B80(void);
extern void sub_08004258(void);
extern void sub_08004A60(void);
extern void sub_0800A020(void);
extern void sub_0800C16C(void);
extern void sub_0801345C(void);
extern void sub_08019350(void *, void *, u32);
extern void sub_08019368(void);
void sub_08001C84(void)
{
  G *new_var;
  s32 sp0;
  s32 sp4;
  G *g;
  *((vu16 *) 0x04000000) = 0;
  *((vu16 *) 0x05000000) = 0;
  D_030009DC = 0;
  sp0 = 0xA0;
  sub_08019350(&sp0, D_030001CC, 0x01000100);
  sub_08004A60();
  D_0300410C = 0;
  D_03005F94 = 1;
  D_03004110 = 0;
  sub_0800C16C();
  sub_08000DFC(*((s32 *) (((u8 *) D_03000A18) + 0x16C)), D_080311B8);
  D_03000A18->x1B = 0;
  new_var = D_03000A18;
  g = D_03000A18;
  D_03000A18->x3C = 0;
  D_03000A18->x38 = 0;
  D_03000A18->e[D_03000A18->x18].f4 = (D_03000A18->e[D_03000A18->x18].f8 = 0);
  D_03000A18->e[D_03000A18->x18].fC = (D_03000A18->e[D_03000A18->x18].f10 = 0);
  D_030009DC = sub_08002E70;
  D_03000A18->x20 = 1;
  if (D_03000A18->x1A == 0)
  {
    do
    {
      sub_08019368();
      sub_08000D10(0);
      sp4 = 0;
      sub_08019350(&sp4, (void *) D_03000A18->e[D_03000A18->x17].f0, 0x01000200);
      sub_0801345C();
      sub_08003818();
      sub_08003B80();
      sub_08004258();
      sub_0800A020();
      if (D_03000A18->x0 != 0)
      {
        D_03000A18->x0--;
      }
      if (D_03000A18->x13 != 0)
      {
        D_03000A18->x13--;
      }
      D_030032AC = 1;
    }
    while (D_03000A18->x1A == 0);
  }
  while (D_03000A18->x13 <= 0xE)
  {
    while ((D_04000006 & 0xFF) > 0xA0)
    {
    }

    sub_08019368();
    D_03000A18->x13++;
  }

}
