#include "common.h"

#define G D_03000A18
#define DMA3(s, d, c) { vu32 *dmaRegs = (vu32 *)0x040000D4; dmaRegs[0] = (u32)(s); dmaRegs[1] = (u32)(d); dmaRegs[2] = (c); dmaRegs[2]; }
typedef struct Ob
{
  u8 pad0[0x98];
  struct Ob *next;
  u8 pad9C[0x30];
  u8 unkCC[4];
  u32 unkD0;
  u8 padD4[0x57];
  u8 unk12B;
  u8 unk12C;
  u8 pad12D[0xB];
  u8 unk138;
} Ob;
typedef struct 
{
  void *tiles;
  u8 pad[0x30];
} Block;
typedef struct 
{
  u16 unk0;
  u8 pad2[0xA];
  u32 flags;
  u8 pad10;
  u8 unk11;
  u8 pad12[4];
  u8 unk16;
  u8 unk17;
  u8 pad18[0xB];
  u8 unk23;
  u8 pad24[0x54];
  Block blocks[4];
  u8 pad148[0x1A];
  u16 unk162;
  u8 pad164[8];
  void *unk16C;
} Gm;
extern Gm *D_03000A18;
extern Ob *D_030032B0;
extern u8 D_03004002, D_03004003, D_03004004, D_03004005, D_03004006, D_03004007, D_03004008, D_03004009;
extern u8 D_0300400A, D_0300400B, D_0300400C, D_03004076;
extern u16 D_03004000, D_03003FFE, D_03003FFA, D_03003FF8, D_03003FFC, D_03004010, D_03004012, D_03004014, D_030009D0;
extern s16 D_0300400E;
extern s16 D_03004016;
extern s32 D_0300401C;
extern Ob *D_03004038;
extern Ob *D_03004034;
extern Ob *D_03004030;
extern u8 D_030005CC[];
extern u8 D_08031438[];
extern u8 D_08031238[];
extern u8 D_0802E958[];
extern u8 D_080311B8[];
extern u8 D_08030A98[];
extern u8 D_08031580[];
extern u16 D_08031508[];
extern void sub_08011464(void);
extern void sub_08010458(void);
extern void sub_080006FC(void *, s32, s32, s32, s32);
extern s32 sub_08000D58(s32);
extern void sub_08002F44(s32);
extern Ob *sub_08003528(s32);
extern void sub_08003818(void);
extern void sub_08003B80(void);
extern void sub_08004258(void);
extern void sub_08004924(void *, void *);
extern void sub_080049B4(void *);
extern void sub_0800BB90(s32);
extern Ob *sub_0800F85C(s32, s32, s32, u16, u16);
extern void sub_0800FAE0(void);
extern void sub_08010184(void);
extern void sub_080109B8(void);
extern void sub_08010D10(void);
extern void sub_08019350(void *, void *, u32);
extern s32 sub_080193AC(s32, s32);
extern void sub_0801AF24(void *, void *, ...);
inline static void InitScreen(void)
{
  Ob *o = D_030032B0;
  u32 size;
  u8 *src;
  void *dst;
  G->unk23 = 1;
  DMA3(D_08031438, 0x05000000, 0x84000008);
  DMA3(D_08031238, 0x05000200, 0x84000080);
  DMA3(D_0802E958, 0x06004000, 0x84000850);
  *((vu16 *) 0x04000010) = 0;
  *((vu16 *) 0x04000012) = 0;
  DMA3(G->unk16C, 0x06008000, 0x84000200);
  DMA3(D_080311B8, 0x050001C0, 0x84000010);
  src = D_08030A98;
  dst = G->blocks[G->unk16].tiles;
  size = 0x140;
  if (size != 0)
    sub_08019350(src, dst, size);
  dst = G->blocks[G->unk17].tiles;
  sub_08019350(src, dst, size);
  G->unk23 = 0;
  for (; o != 0; o = o->next)
  {
    if ((!(o->unk138 & 4)) && (o->unk12B != 0))
      sub_080049B4(o);
  }
}

void sub_08010E0C(void)
{
  if (G->flags & 0x20)
  {
    Ob *p;
    InitScreen();
    sub_0800FAE0();
    sub_0800BB90(1);
    D_03003FFE = D_03004000 = D_03004008 = D_0300400B = D_0300400A = D_03004007 = D_03004010 = D_03004012 = D_03004005 = D_0300400C = D_03004004 = D_03004014 = D_0300401C = 0;
    D_03003FF8 = D_03003FFA = 0;
    D_03004076 = 1;
    D_03004009 = 0x10;
    D_0300400E = -1;
    D_03004038 = sub_0800F85C(0x78, 0x74, 6, 0, 0);
    sub_08004924(D_03004038, sub_08011464);
    D_03004038->unkD0 = 0;
    D_03004034 = sub_08003528(0);
    D_03004034->unk138 = 4;
    sub_08010184();
    p = sub_0800F85C(-0x20, 0x74, 4, G->unk162, D_03003FFE++);
    sub_08004924(p, sub_08010458);
    D_03003FFC = p->unk12C;
    D_03004006 = 1;
    D_03004002 = D_03004003 = 0;
    D_03003FFE++;
    G->flags &= ~0x20;
  }
  if (D_03004006 != 0)
  {
    if (G->unk0 <= 4)
      G->unk0++;
    sub_0801AF24(D_030005CC, D_08031580, sub_08000D58(3));
    sub_080006FC(D_030005CC, -1, 8, 14, 0);
    if (D_030009D0 & 1)
    {
      if (G->unk11 != 0)
        sub_08002F44(3);
      D_03004006 = 0;
    }
  }
  else if (D_03004005 == 0)
  {
    u16 i;
    u16 *pal;
    if (G->unk0 != 0)
      G->unk0--;
    pal = (u16 *)0x050002E0;
    for (i = 0; i < 16; i++)
      pal[i] = D_08031508[(D_0300400A + i) & 15];
    D_0300401C += 0x5A5;
    if (D_0300401C > 0x7FFF)
    {
      if (D_03003FFE < D_03003FFC)
      {
        D_03004030 = sub_0800F85C(0, 0x74, 4, G->unk162, D_03003FFE++);
        sub_08004924(D_03004030, sub_08010458);
        D_03004000 = 0;
      }
    }
    D_0300401C &= 0x7FFF;
    D_03004008 = D_0300401C >> 8;
    D_03004000++;
    D_0300400A++;
    D_03004016 = (sub_080193AC(D_03003FFA << 8, D_03003FF8) * 5) / 256;
  }
  sub_08003818();
  sub_08003B80();
  sub_08004258();
  if (D_03004005 != 0)
  {
    G->flags |= 0x40;
    if (G->unk0 <= 4)
      G->unk0++;
    sub_080109B8();
    sub_08010D10();
  }
  D_03004004 = D_03004010;
}
