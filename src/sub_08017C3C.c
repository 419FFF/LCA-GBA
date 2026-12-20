#include "common.h"

struct Ch
{
  s32 f0;
  s32 f4;
  u32 f8;
  s32 fC;
  s32 f10;
  s32 f14;
  s32 f18;
  u32 f1C;
};
struct Voice
{
  s32 f0;
  s32 f4;
  u32 f8;
  s32 fC;
  s32 f10;
  s32 f14;
  s32 f18;
  u32 f1C;
  s32 f20;
  s32 f24;
  struct Ch *f28;
  s32 f2C;
  s32 f30;
  s32 f34;
  s32 pad[(0x7C / 4) - 14];
};
struct Eng
{
  s32 f0;
  s32 f4;
  s32 pad[3];
  s32 f14;
  s32 pad2[4];
  s32 f28;
  s32 f2C;
};
struct Ent
{
  s32 off;
  s32 len;
  s32 f8;
};
extern struct Eng D_030047DC;
extern struct Voice D_0300530C[];
extern struct 
{
  u8 *e;
  u32 m;
} D_03005D84;
extern struct Voice *sub_08017478(s32);
extern void sub_080184F4(struct Ch *);
extern s32 sub_08019358(s32, s32);
inline s32 inline_fn(struct Ch *arg0)
{
  return arg0->f14;
}

void sub_08017C3C(struct Ch *ch)
{
  struct Voice *v;
  s32 idx;
  s32 n;
  s32 a;
  s32 b;
  s32 c;
  s32 d;
  s32 t;
  if (ch != 0)
  {
    struct Voice *q = &D_0300530C[D_030047DC.f2C];
    n = D_030047DC.f28;
    if (n != 0)
    {
      do
      {
        if (q->f28 == ch)
        {
          v = q;
          goto chk;
        }
        n--;
        q++;
      }
      while (n != 0);
    }
    ch->f0 = 1;
  }
  v = 0;
  chk:
  if (v != 0)
  {
    sub_080184F4(ch);
  }
  else
  {
    v = sub_08017478(ch->f8);
  }

  if (v != 0)
  {
    struct Ent *e;
    idx = ch->f4;
    v->f24 = ch->f8;
    v->f28 = ch;
    a = (s32) D_03005D84.e;
    e = (struct Ent *) ((idx * 12) + ((s32) D_03005D84.e));
    a += e->off;
    v->f4 = a;
    v->f20 = a;
    b = a + e->len;
    v->f14 = b;
    v->fC = 0;
    d = ch->fC;
    if (d >= 0)
    {
      c = (b - a) - d;
    }
    else
    {
      c = 0;
    }
    v->f18 = c;
    t = ch->f18;
    if (t == 0)
    {
      t = (((struct Ent *) D_03005D84.e) + idx)->f8;
    }
    v->f2C = t;
    v->f10 = sub_08019358(t << 12, D_030047DC.f4) << 4;
    v->f30 = ch->f10;
    v->f34 = inline_fn(ch);
    if (D_030047DC.f14 != 0)
    {
      v->f8 = ((ch->f10 * (0x40 - inline_fn(ch))) * D_03005D84.m) >> 14;
      v->f1C = (D_03005D84.m * (ch->f10 * (inline_fn(ch) + 0x40))) >> 14;
    }
    else
    {
      v->f8 = (ch->f10 * D_03005D84.m) >> 8;
    }
    v->f0 = 0;
    ch->f0 = 0;
  }
}
