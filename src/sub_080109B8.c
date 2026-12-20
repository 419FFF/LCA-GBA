#include "common.h"

typedef struct 
{
  u8 *a;
  u16 *b;
} Pair;
extern u16 D_03004074;
extern u8 D_03004076;
extern s8 D_0300400C;
extern Pair D_03004044[];
extern Pair D_0300406C;
extern u16 D_030009D0;
extern u32 D_030009D8;
extern u8 *D_03004034;
extern u8 *D_03004038;
extern u8 *D_0300403C;
extern u8 *D_03004030;
extern u16 D_03004016;
extern u8 *D_03000A18;
extern u8 *D_03000A1C;
extern u32 *D_030032B8;
extern u16 D_03003FCC[];
extern void sub_0800431C(void *, u32, s32);
extern void sub_08003474(void *);
extern void sub_08017934(void);
extern void sub_0800BB90(s32);
extern void sub_08002F80(void);
extern void sub_0800AD94(u8);
extern void sub_0800CF78(void);
extern void sub_08007580(void *);
extern void sub_0800492C(void *, void *);
extern void sub_08005DF4(void);
extern void sub_0800D2B0(void *);
void sub_080109B8(void)
{
  Pair sp[5];
  u8 new_var;
  u32 word;
  int new_var2;
  s8 i = 0;
  int new_var3;
  u8 n = (*((u8 *) (&D_03004074))) + 1;
  s8 j = 0;
  u8 jj;
  u16 k;
  for (; i < (D_03004074 + 1); i++)
  {
    if (i == (D_03004074 >> 1))
    {
      sp[i] = D_0300406C;
    }
    else
    {
      sp[i] = D_03004044[j++];
    }
    sub_0800431C(sp[i].a, *sp[i].b, 0x19);
  }

  if (D_03004076)
  {
    if (sp[D_0300400C].a == D_0300406C.a)
    {
      D_0300400C++;
    }
    D_03004076 = 0;
  }
  if (D_030009D0 & 0x20)
  {
    sub_0800431C(sp[D_0300400C].a, *sp[D_0300400C].b, 0x19);
    D_0300400C--;
  }
  if (D_030009D0 & 0x10)
  {
    sub_0800431C(sp[D_0300400C].a, *sp[D_0300400C].b, 0x19);
    D_0300400C++;
  }
  {
    s8 m = n;
    if (D_0300400C == m)
    {
      D_0300400C = 0;
    }
    if (D_0300400C < 0)
    {
      D_0300400C = m - 1;
    }
  }
  sub_0800431C(sp[D_0300400C].a, sp[D_0300400C].b[3], 0x19);
  if (D_030009D8 & 8)
  {
    sub_0800431C(D_03004034, 0x24D, 0);
  }
  else
  {
    *((u32 *) (D_03004034 + 0xD0)) = 0;
  }
  *((u8 *) (D_03004034 + 0x128)) = 12;
  {
    u8 *o = D_03004034;
    *((u32 *) (o + 0x20)) = *((u32 *) (sp[D_0300400C].a + 0x20));
    *((u32 *) (o + 0x24)) = 0x23;
  }
  if (!(D_030009D8 & 3))
  {
    D_03000A18[0x12E]++;
    D_03000A18[0x12E] &= 7;
  }
  if ((D_030009D0 & 1) && (D_03004016 == 0))
  {
    u8 b = sp[D_0300400C].a[0x13D];
    word = (word & 0xFFFFFF00) | b;
    sub_08003474(D_03004034);
    sub_08003474(D_03004038);
    sub_08003474(D_0300403C);
    sub_08003474(D_03004030);
    new_var2 = 1;
    if (*((u32 *) (D_03000A1C + 0x9C)))
    {
      u8 *p;
      sub_08003474(*((void **) (D_03000A1C + 0x9C)));
      p = D_03000A1C;
      *((u32 *) (p + 0x9C)) = 0;
      *((u16 *) (p + 0x10C)) = 0;
    }
    sub_08017934();
    for (k = 0; k <= 4; k++)
    {
      sub_08003474(D_03004044[k].a);
    }

    sub_08003474(D_0300406C.a);
    sub_0800BB90(0);
    sub_08002F80();
    D_03000A18[0x23] = new_var2;
    {
      u8 *g = D_03000A18;
      *((u32 *) (g + 0xC)) &= ~0x50;
      sub_0800AD94(g[0x14]);
    }
    for (jj = 0; jj < 12; jj++)
    {
      D_03003FCC[jj] = 0x384;
    }

    sub_0800CF78();
    {
      u32 *old = D_030032B8;
      D_030032B8 = (u32 *) D_03000A1C;
      sub_08007580(&word);
      D_030032B8 = old;
    }
    D_03000A18[0x23] = (new_var3 = 0);
    {
      u8 *p = D_03000A1C;
      *((u16 *) (p + 0xFE)) = new_var3;
      *((u16 *) (p + 0xFC)) = new_var3;
    }
    *((u16 *) (D_03000A1C + 0x112)) = new_var3;
    *((u16 *) (D_03000A1C + 0x114)) = 0x78;
    sub_0800492C(D_03000A1C, sub_08005DF4);
    {
      u8 *q = D_03000A1C;
      new_var = *((u8 *) (&word));
      q[0x13D] = new_var;
    }
    sub_0800D2B0(D_03000A1C);
  }
}
