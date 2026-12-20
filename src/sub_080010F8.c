#include "common.h"

typedef struct 
{
  u32 a;
  u8 pad[0x34 - 4];
} E;
typedef struct 
{
  u8 pad[0x19];
  u8 unk19;
  u8 unk1A;
  u8 pad1B[0x78 - 0x1B];
  E e[1];
} G;
extern G *D_03000A18;
extern u32 D_03003D54;
extern u32 D_03003D58;
extern void sub_08019350(u32, u32, u32);
inline u8 *inline_fn(u8 *arg0, u8 arg1, int arg2)
{
  return arg0 + (arg1 * arg2);
}

void sub_080010F8(void)
{
  u32 a = D_03003D54;
  G *g = D_03000A18;
  u32 b = g->e[g->unk19].a;
  u32 c = D_03003D58;
  u8 *f = ((u8 *) g) + 0x7C;
  u32 d = *((u32 *) inline_fn(f, g->unk19, 0x34));
  u16 i;
  if (g->unk1A == 5)
  {
    i = 0;
    do
    {
      sub_08019350(a, b, 0x10);
      sub_08019350(c, d, 0x10);
      sub_08019350(a + 0x40, b + 0x800, 4);
      sub_08019350(c + 0x40, d + 0x800, 4);
      a += 0x80;
      c += 0x80;
      b += 0x40;
      d += 0x40;
      i++;
    }
    while (i <= 0x1B);
  }
  else
  {
    vu32 *r;
    i = 0;
    r = (vu32 *) 0x040000D4;
    do
    {
      r[0] = a;
      r[1] = b;
      r[2] = 0x84000010;
      r[2];
      r[0] = c;
      r[1] = d;
      r[2] = 0x84000010;
      r[2];
      r[0] = a + 0x40;
      r[1] = b + 0x800;
      r[2] = 0x84000004;
      r[2];
      r[0] = c + 0x40;
      r[1] = d + 0x800;
      r[2] = 0x84000004;
      r[2];
      a += 0x80;
      c += 0x80;
      b += 0x40;
      d += 0x40;
      i++;
    }
    while (i <= 0x1B);
  }
}
