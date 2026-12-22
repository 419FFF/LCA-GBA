#include "common.h"

struct Hdr { u32 a; u32 b; u32 c; u32 count; u32 e; u32 f; u8 g; u8 h; u8 i; u8 j; };
struct G {
  u8 p0[0xC]; u32 fC; u8 p10[0x11]; u8 f21; u8 p22[0x14]; u16 f36; u8 p38[0x130]; u32 f168; u32 f16C;
  u8 p170[0xC]; u8 *f17C; u8 p180[0x10]; u32 *f190; u32 *f194; u32 *f198; u8 p19c[0x1C]; u32 f1B8;
};
struct Buf { u32 n; u8 pad[0x200]; };
struct W { u8 p0[0x180]; u32 f180; };
extern struct G *D_03000A18;
extern u8 *D_03003D3C;
extern struct Hdr D_03003DF8;
extern u8 *D_03003DE8[];
extern u32 D_03003E14;
extern u8 *D_03003E18;
extern u8 *D_03003E1C[];
extern u8 *D_03003D40;
extern u16 *D_03003D44, *D_03003D48, *D_03003D4C, *D_03003D50;
extern struct W *D_030001C4;
extern u8 D_080311B8[];
extern void sub_080016E0(void);
extern void sub_080092FC(void *, s32, void *);
extern void sub_0800A23C(void *);
extern void sub_08019350(void *, void *, u32);
extern void sub_08000DFC(u32, void *);
#define GET(table, idx) (D_03000A18->f17C + D_03000A18->table[idx])
#define READ8(dst) { u8 v = *r5; r5++; dst = v; }
#define READ32(dst) { u32 v = *(u32 *)r5; r5 += 4; dst = v; }
static inline void LoadTiles(u8 slot, u8 id)
{
  struct Buf buf;
  u8 *r4;
  u32 *p;
  r4 = GET(f194, id);
  D_03003E18 = r4;
  p = (u32 *)r4;
  buf.n = *p++;
  if (slot <= 1)
  {
    sub_08019350(p, (void *)0x05000000, 0x80);
    *(u16 *)0x05000000 = 0;
    sub_080092FC(r4 + 0x204, 0, D_03003D40);
    sub_08019350(D_03003D40, (void *)(D_03003E14 + 0x06000000), (buf.n * 32 / 4) & 0x1FFFFF);
    D_03003E14 += buf.n * 32;
  }
}
static inline void LoadAnim(u8 slot, u8 id)
{
  u8 *r2 = GET(f198, id);
  if (slot <= 1)
  {
    D_03003E1C[slot] = 0;
    if (id != 0xFF)
      D_03003E1C[slot] = r2;
  }
}
static inline u8 Read8(u8 **p)
{
  u8 v = **p;
  (*p)++;
  return v;
}
void sub_0800A4B8(u8 arg0)
{
  u8 *save;
  u16 i;
  u8 *r5;
  s32 k;
  struct G *g;
  r5 = GET(f190, arg0);
  save = 0;
  sub_080016E0();
  D_03003D3C = r5;
  READ32(D_03003DF8.a);
  READ32(D_03003DF8.b);
  READ32(D_03003DF8.c);
  READ32(D_03003DF8.count);
  READ32(D_03003DF8.e);
  READ32(D_03003DF8.f);
  READ8(D_03003DF8.g);
  READ8(D_03003DF8.h);
  READ8(D_03003DF8.i);
  READ8(D_03003DF8.j);
  for (i = 0; i < D_03003DF8.a; i++)
  {
    u32 sz = *(u32 *)r5;
    r5 += 4;
    save = r5;
    r5 += sz;
  }
  for (i = 0; i < D_03003DF8.count; i++)
  {
    u8 b0;
    u8 b1;
    u32 sz;
    b0 = Read8(&r5);
    b1 = Read8(&r5);
    r5 += 2;
    READ32(sz);
    if (i <= 1)
      D_03003DE8[i] = r5;
    r5 += sz;
    LoadTiles(i, b0);
    LoadAnim(i, b1);
  }
  D_03000A18->f21 = D_03003DF8.count;
  sub_080092FC(save, 0, D_03003D40);
  g = D_03000A18;
  if (!(g->fC & 0x40))
  {
    D_030001C4->f180 = 0;
    g->f1B8 = 0;
    sub_0800A23C(r5);
  }
  sub_08019350((void *)D_03000A18->f168, (void *)0x05000200, 0x80);
  for (k = 0; k < 0x400; k++)
    D_03003D44[k] = D_03003D48[k] = k;
  for (k = 0; k < 0x100; k++)
    D_03003D4C[k] = D_03003D50[k] = 0;
  sub_08000DFC(D_03000A18->f16C, D_080311B8);
  D_03000A18->f36 = 0;
}
