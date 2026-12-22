#include "common.h"

#define REG_VCOUNT (*(vu16 *)0x04000006)
#define G D_03000A18
#define P (*pg)
typedef struct { u32 words[3]; } Triple;
typedef struct { void *tiles; u8 padding[0x30]; } Block;
typedef struct {
  u16 unk0; u8 pad2[0xA]; u32 unkC; u8 pad10[3]; u8 unk13; u8 unk14; u8 pad15; u8 unk16; u8 unk17;
  u8 pad18[2]; u8 unk1A; u8 unk1B; u8 pad1C[7]; u8 unk23; u8 pad24[0x10]; u16 unk34; u8 pad36[0x32];
  Triple unk68; u8 pad74[0x10]; Block blocks[1];
} Gm;
extern Gm *D_03000A18;
typedef struct { u8 pad[0x14]; Triple first; Triple second; u8 rest[0x128 - 0x2C]; u8 flag; } Actor;
extern Actor *D_03000A1C;
extern void *D_030009DC;
extern u16 D_030009D0;
extern u8 D_030009CC;
extern u8 D_030032AC;
extern u8 D_03004110;
extern u8 D_03005F94;
extern u8 D_03005F8C;
extern u16 D_030032B6;
extern s32 D_0300410C;
extern void sub_08002E00(void);
extern void sub_08005DF4(void);
extern void sub_08019350(void *, void *, u32);
extern void sub_0801AE94(void *, s32, s32);
extern void sub_08004A60(void);
extern void sub_0800C16C(void);
extern void sub_0800A7F8(u8, s32, s32);
extern void sub_08019368(void);
extern void sub_08000D10(void *);
extern void sub_080012D0(void);
extern void sub_080179CC(void);
extern void sub_08018120(void);
extern void sub_0801835C(s32, s32, s32);
extern void sub_08004258(void);
extern void sub_08000DFC(void *, void *);
extern void CheckCheatCodes(void);
extern void sub_08012B3C(void);
extern void sub_0800A020(void);
extern void sub_080121FC(void *);
extern void sub_08003818(void);
extern void sub_08003B80(void);
extern void sub_0800CF78(void);
extern void sub_0800D008(void);
extern void sub_08010E0C(void);
extern u8 D_030001CC[];
extern u8 D_03003FCC[];
extern u8 D_0300328C[];
extern u8 D_080311B8[];
void sub_08001DF0(void)
{
  s32 z;
  Gm **pg;
  *((vu16 *) 0x04000000) = 0;
  *((vu16 *) 0x05000000) = 0;
  D_030009DC = 0;
  z = 0xA0;
  sub_08019350(&z, D_030001CC, 0x01000100);
  sub_08004A60();
  D_0300410C = 0;
  D_03005F94 = 1;
  D_03004110 = 0;
  sub_0801AE94(D_03003FCC, 0, 0x18);
  D_030009CC = 0;
  G->unk1B = 0;
  G->unk34 = 0;
  G->unk13 = 15;
  D_030032B6 = 0;
  sub_0800C16C();
  *((u8 *) (((u8 *) G) + 0x15E)) = 0;
  D_030032AC = 0;
  D_03005F8C = 1;
  D_0300410C = 0;
  sub_0800A7F8(G->unk14, 1, 0);
  D_030009DC = sub_08002E00;
  if (G->unk1A == 1)
  {
    do
    {
      s32 y; s32 w; s32 v;
      pg = &D_03000A18;
      sub_08019368();
      sub_08000D10(D_03000A1C);
      sub_080012D0();
      y = 0;
      sub_08019350(&y, P->blocks[P->unk17].tiles, 0x01000200);
      if ((((D_030009D0 & 8) && (P->unk13 == 0)) && (P->unk34 == 0)) && ((P->unkC & 0x218) == 0x200))
      {
        P->unk1B ^= 1;
        D_03000A1C->flag = 0;
        if (P->unk1B) sub_080179CC(); else sub_08018120();
        sub_0801835C(1, 0x3F, 0);
        w = 0;
        sub_08019350(&w, P->blocks[P->unk17].tiles, 0x01000200);
        v = 0;
        sub_08019350(&v, P->blocks[P->unk16].tiles, 0x01000200);
        sub_08004258();
        sub_08000DFC(*((void **) (((u8 *) P) + 0x16C)), D_080311B8);
        sub_0801AE94(D_0300328C, 0, 0x1E);
      }
      if (G->unk1B)
      {
        CheckCheatCodes();
        sub_08012B3C();
        sub_0800A020();
        if (G->unk0 <= 4) G->unk0 = G->unk0 + 1;
      }
      else if (G->unkC & 8)
      {
        D_03000A1C->flag = 0;
        {
          u8 *o = *((u8 **) (((u8 *) G) + 0x1B0));
          if ((*((void **) (o + 0xDC))) == sub_08005DF4)
          {
            u8 flag = o[0x129];
            o[0x128] = flag;
          }
        }
        sub_080121FC(*((void **) (((u8 *) G) + 0x1AC)));
        sub_08003818();
        sub_08003B80();
        sub_08004258();
        sub_0800A020();
      }
      else if (G->unkC & 1)
      {
        while (G->unk13 <= 14)
        {
          while ((REG_VCOUNT & 0xFF) > 0xA0) { ; }
          G->unk13++;
          sub_08019368();
        }
        P->unk23 = 1;
        {
          Actor *obj = D_03000A1C;
          obj->second = P->unk68;
          obj->first = obj->second;
        }
        sub_0800CF78();
        sub_08004258();
        P->unk23 = 0;
        P->unkC &= ~1;
      }
      else if (G->unkC & 0x10)
      {
        sub_08010E0C();
      }
      else
      {
        sub_0800D008();
        sub_08003818();
        sub_08003B80();
        sub_08004258();
        sub_0800A020();
        if ((G->unk34 == 0) && (G->unk0 != 0)) G->unk0--;
      }
      D_030032AC = 1;
    }
    while (P->unk1A == 1);
  }
  while (G->unk13 <= 14)
  {
    while ((REG_VCOUNT & 0xFF) > 0xA0) { ; }
    sub_08019368();
    G->unk13++;
  }
  G->unkC = 0;
}
