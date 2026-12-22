#include "common.h"

typedef struct Menu Menu;
typedef struct Item
{
  u16 flags;
  u8 p2[6];
  void (*fn)(void);
  Menu *sub;
  u8 p10[4];
} Item;
struct Menu
{
  u8 p0[0xC];
  Item *items;
  u8 count;
};
typedef struct { u8 p[0x1A]; u8 f1A; u8 f1B; u8 p2[0x150]; u32 f16C; } G;
typedef struct { u8 p[0xFC]; u16 fFC; } O;
extern u16 D_030009D0;
extern G *D_03000A18;
extern O *D_03000A1C[];
extern Menu *D_0300410C;
extern s8 D_03004110;
extern s16 D_03004334;
extern Menu D_03005F78;
extern u8 D_03005F8C;
extern void sub_0801835C(s32, s32, s32);
extern void sub_08000DFC(u32, void *);
extern u8 D_080311B8[];
extern void _call_via_r0_08019370(void (*)(void));
void sub_080128E0(void)
{
  u16 keys = D_030009D0;
  Item *it;
  if (D_03000A18->f1A == 5)
  {
    u16 i;
    D_030009D0 = 0;
    D_03000A1C[1]->fFC &= 0xFFF7;
    for (i = 0; (s32)i < D_03004334; i++)
      D_030009D0 |= D_03000A1C[i]->fFC;
  }
  if (D_030009D0 & 0x30)
  {
    Menu *m;
    s32 idx;
    Item *base;
    sub_0801835C(0x1E, 0x3F, 0);
    m = D_0300410C;
    idx = D_03004110;
    base = m->items;
    it = (Item *)((u8 *)(idx * 20) + (u32)base);
    if ((it->flags & 1) && it->fn != 0)
      _call_via_r0_08019370(it->fn);
  }
  if (D_030009D0 & 0x40)
  {
    Menu *m;
    sub_0801835C(0x1E, 0x3F, 0);
    if ((--D_03004110) < 0)
      D_03004110 = D_0300410C->count - 1;
    m = D_0300410C;
    if (m->items[D_03004110].flags & 4)
    {
      if ((--D_03004110) < 0)
        D_03004110 = m->count - 1;
    }
  }
  if (D_030009D0 & 0x80)
  {
    Menu *m;
    s32 v;
    sub_0801835C(0x1E, 0x3F, 0);
    v = ++D_03004110;
    m = D_0300410C;
    if (v >= m->count)
      D_03004110 = 0;
    if (m->items[D_03004110].flags & 4)
    {
      if ((++D_03004110) >= m->count)
        D_03004110 = 0;
    }
  }
  if (D_030009D0 & 1)
  {
    Menu *m;
    s32 idx;
    Item *base;
    sub_0801835C(4, 0x3F, 0);
    m = D_0300410C;
    idx = D_03004110;
    base = m->items;
    it = (Item *)((u8 *)(idx * 20) + (u32)base);
    if (it->flags & 2)
    {
      D_0300410C = it->sub;
      D_03004110 = 0;
    }
    else if (it->flags & 1)
    {
      if (it->fn != 0)
        _call_via_r0_08019370(it->fn);
    }
    else if (it->flags & 8)
    {
      if (it->fn != 0)
        _call_via_r0_08019370(it->fn);
    }
  }
  if (D_030009D0 & 2)
  {
    if (D_03000A18->f1B == 0)
      sub_0801835C(4, 0x3F, 0);
    if (D_0300410C != &D_03005F78)
    {
      D_0300410C = &D_03005F78;
      D_03004110 = 0;
    }
  }
  if (D_030009D0 & 8)
  {
    sub_0801835C(0x1B, 0x3F, 0);
    D_0300410C = &D_03005F78;
    D_03004110 = 0;
    D_03005F8C = 1;
    sub_08000DFC(D_03000A18->f16C, D_080311B8);
  }
  D_030009D0 = keys;
}
