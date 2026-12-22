#include "common.h"

#define G D_03000A18
#define TBL(g) (((GS *)(g))->tbl[(g)[0x17]].p)
extern void sub_080004CC(u8);
extern void sub_080006FC(s32, s32, s32, s32, s32);
extern void sub_08000D10(s32);
extern s32 sub_08000D58(s32);
extern void sub_08000DFC(s32, s32);
extern void sub_080016E0(void);
extern struct Obj *sub_08003528(s32);
extern void sub_08003818(void);
extern void sub_08003B80(void);
extern void sub_08004258(void);
extern void sub_0800431C(void *, s32, s32);
extern void sub_08004A60(void);
extern void sub_0800A020(void);
extern void sub_0800A7F8(u8, s32, s32);
extern void sub_0800AB98(s32);
extern u8 sub_0800AC94(s32);
extern void sub_08014104(void);
extern void sub_080141AC(void);
extern void sub_08014288(void);
extern void sub_080142F0(void);
extern void sub_08017934(void);
extern void sub_08019350(s32 *, s32, s32);
extern void sub_08019368(void);
extern s32 sub_0801AF24(s32, s32, s32);
extern void sub_08002E70(void);
typedef struct { s32 p; u8 pad[0x30]; } TE;
typedef struct { u16 u0; u8 pad2[0x11]; u8 u13; u8 pad14[3]; u8 u17; u8 pad18[2]; u8 u1A; u8 pad1B[0x84 - 0x1B]; TE tbl[8]; } GS;
struct Obj { u8 p0[0x20]; s32 x; s32 y; u8 p28[0x100]; u8 state; u8 p129[0xF]; u8 flags; };
extern u8 *D_03000A18;
extern u32 D_030009DC;
extern u8 D_030032AC;
extern u16 D_030032B6;
extern u16 D_030009D0;
extern u8 D_030001CC[];
extern u8 D_030005CC[];
extern u8 D_0801F51C[];
extern u8 D_0801F524[];
extern u8 D_0801F52C[];
extern u8 D_0801F534[];
extern u8 D_0801F53C[];
extern u8 D_080310D8[];
extern u8 D_080311B8[];
void sub_08001804(void)
{
  s32 sp4; s32 sp8; s32 spC; s32 sp10; s32 sp14; u32 sp18;
  struct Obj *sp1C; struct Obj *a; struct Obj *b;
  *((vu16 *) 0x04000000) = 0;
  *((vu16 *) 0x05000000) = 0;
  D_030009DC = 0;
  sp4 = 0xA0;
  sub_08019350(&sp4, (s32) D_030001CC, 0x01000100);
  sub_08004A60();
  if (G[0x12F] != 0) {
    sub_0800A7F8(sub_0800AC94((s32) D_0801F51C), 1, 1);
  } else {
    sub_0800A7F8(sub_0800AC94((s32) D_0801F524), 1, 1);
  }
  sub_080142F0();
  sub_08000DFC(*((s32 *) (G + 0x16C)), (s32) D_080311B8);
  D_030009DC = (u32) sub_08002E70;
  while (G[0x1A] == 2) {
    sub_08019368();
    sp8 = 0;
    sub_08019350(&sp8, TBL(G), 0x01000200);
    sub_08000D10(0);
    sub_0800AB98(6);
    sub_08014288();
    sub_08003818();
    sub_08003B80();
    sub_08004258();
    sub_0800A020();
    D_030032AC = 1;
    if (G[0x13] != 0) G[0x13]--;
    if ((*((u16 *) G)) != 0) (*((u16 *) G))--;
  }
  sub_0800AB98(1);
  if (G[0x12F] != 0) {
    sub_080016E0();
    sub_08000DFC(*((s32 *) (G + 0x174)), (s32) D_080310D8);
    sub_08004A60();
    if (G[0x12F] != 0) {
      do {
        sub_08019368();
        *((vu16 *) 0x05000000) = 0;
        sub_08000D10(0);
        spC = 0;
        sub_08019350(&spC, TBL(G), 0x01000200);
        sub_080141AC();
        D_030032B6 = 0;
        D_030032AC = 1;
      } while (G[0x12F] != 0);
    }
    D_030009DC = 0;
    sub_0800A7F8(sub_0800AC94((s32) D_0801F52C), 0, 0);
    sub_08000DFC(*((s32 *) (G + 0x174)), (s32) D_080310D8);
    D_030009DC = (u32) sub_08002E70;
    { u8 selection = G[0x12D]; G[0x12C] = selection; }
    sub_080004CC(G[0x12C]);
    if ((D_030009D0 & 0x3FF) == 0) {
      do {
        sub_08019368();
        sub_08000D10(0);
        sp10 = 0;
        sub_08019350(&sp10, TBL(G), 0x01000200);
        sub_08003818();
        sub_08003B80();
        sub_08014104();
        sub_08004258();
        sub_0800A020();
        D_030032AC = 1;
      } while ((D_030009D0 & 0x3FF) == 0);
    }
  } else {
    sp14 = 0; sp18 = 0; b = 0; sp1C = 0;
    D_030009DC = 0;
    sub_0800A7F8(sub_0800AC94((s32) D_0801F534), 0, 0);
    sub_08000DFC(*((s32 *) (G + 0x174)), (s32) D_080310D8);
    sub_08004A60();
    D_030009DC = (u32) sub_08002E70;
    if (((s8) G[0x12C]) == 4) {
      a = sub_08003528(0);
      a->flags |= 4;
      a->state = 0xC;
      a->x = -0x20;
      a->y = 0x46;
      sub_0800431C(a, 0x272, 0);
      sp1C = a;
      a = sub_08003528(0);
      a->flags |= 4;
      a->state = 0xC;
      a->x = 0x110;
      a->y = 0x46;
      sub_0800431C(a, 0x273, 0);
      b = a;
    }
    do {
      sub_08019368();
      sub_08000D10(0);
      sp10 = 0;
      sub_08019350(&sp10, TBL(G), 0x01000200);
      if (((s8) G[0x12C]) == 4) {
        s32 v = sp1C->x;
        if (v <= 0x53) {
          v += 5;
          sp1C->x = v;
          if (v > 0x58) sp1C->x = 0x58;
        }
        v = b->x;
        if (v > 0xA0) {
          v -= 5;
          b->x = v;
          if (v <= 0x97) b->x = 0x98;
        }
      } else {
        sub_0801AF24((s32) D_030005CC, (s32) D_0801F53C, sub_08000D58(0x5E));
        sub_080006FC((s32) D_030005CC, -1, 0xA, 0xE, 0);
      }
      if (D_030009D0 & 0x3FF) sp14 = 1;
      sp18 = (u16) (sp18 + 1);
      if (sp18 > 0x12B) sp14 = 1;
      sub_08003818();
      sub_08003B80();
      sub_08004258();
      sub_0800A020();
      D_030032AC = 1;
    } while (sp14 == 0);
  }
  while (G[0x13] <= 0xE) {
    while (((*(vu16 *) 0x04000006) & 0xFF) > 0xA0) { }
    sub_08019368();
    G[0x13]++;
  }
  sub_08017934();
}
