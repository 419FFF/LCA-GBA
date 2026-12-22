#include "common.h"

typedef struct { s32 x, y, z; } V3;
typedef struct Ob {
  V3 pos0; u8 pad0C[8]; V3 pos14; V3 pos20; u8 pad2C[0x38]; u32 flags; u32 flags2; u8 pad6C[0x24]; struct Ob *link;
  u8 pad94[8]; s32 f9C; u8 padA0[8]; struct Ob *fA8; u8 padAC[0x5E]; u16 h10A; u16 h10C; u8 pad10E[0x17]; u8 b125;
  u8 pad126[0xA]; u8 b130; u8 pad131[0xC]; u8 b13D;
} Ob;
typedef struct { u8 pad[0xEC]; u16 timers[4]; } Game;
extern s16 D_03004334;
extern Ob *D_03000A1C[];
extern Ob *D_030032D0;
extern s32 *D_030001C4;
extern u16 D_03003E4A;
extern Game *D_03000A18;
extern u32 D_030009D8;
extern u8 D_030005CC[];
extern u8 D_0801F554[];
extern void sub_08003474(void);
extern void sub_0801835C(s32, s32, s32);
extern u32 sub_08019558(u32, u32);
extern u32 sub_080195D0(u32, u32);
extern void sub_0801AF24(void *, void *, s32, u32, u32);
extern void sub_080006FC(void *, s32, s16, s32, s32);
extern s32 sub_0800F63C(u8);
extern s32 sub_0801A324(double);
static inline void SetPos(Ob *o, V3 *v)
{
  o->pos14 = *v;
  o->pos20 = o->pos14;
}
void sub_08005F74(void)
{
  Ob *found = 0;
  u16 i;
  V3 v;
  for (i = 0; i < D_03004334; i++)
  {
    if (D_03000A1C[i]->flags & 0x100)
    {
      found = D_03000A1C[i];
      break;
    }
  }
  if (found == 0)
  {
    D_030032D0->fA8 = found;
    D_030032D0->b125 = 8;
    if (D_030032D0->f9C == 0)
      D_030032D0->h10C = 0x2A;
    for (i = 0; i < D_03004334; i++)
    {
      Ob *p = D_03000A1C[i];
      if (p->link == D_030032D0)
      {
        p->flags |= 0x100;
        if (p->h10A)
          *D_030001C4 = p->h10A = p->b130 = 0;
        break;
      }
    }
    v = D_030032D0->pos0;
    v.y -= 0x700;
    SetPos(D_030032D0, &v);
  }
  else
  {
    s32 h, y;
    D_030032D0->fA8 = found;
    D_030032D0->b125 = 0;
    if (D_030032D0->f9C)
    {
      sub_08003474();
      D_030032D0->h10C = 0;
      D_030032D0->f9C = 0;
    }
    v = found->pos20;
    v.x = sub_0801A324(v.x * 512.0);
    v.z = sub_0801A324(v.z * -512.0);
    h = sub_0800F63C(found->b13D);
    y = v.y - 0xA00;
    v.y = y - h;
    SetPos(D_030032D0, &v);
    if (found->flags2 & 0x400)
      D_030032D0->flags2 |= 0x400;
    else
      D_030032D0->flags2 &= ~0x400;
    for (i = 0; i < D_03004334; i++)
    {
      Ob *p = D_03000A1C[i];
      Ob *q = p->link;
      if (q && (q->flags & 0x100) && D_03003E4A == 0)
      {
        q->flags &= ~0x100;
        p->flags |= 0x100;
        D_03003E4A = 30;
        sub_0801835C(3, 0x3F, 0);
        D_03000A1C[i]->link->link = 0;
      }
      p = D_03000A1C[i];
      if ((p->flags & 0x100) && p->h10A)
        *D_030001C4 = p->h10A = p->b130 = 0;
    }
  }
  for (i = 0; i < D_03004334; i++)
  {
    s32 c = 15;
    s32 n;
    u16 t;
    u16 min, sec;
    if (D_03000A1C[i]->flags & 0x100)
    {
      D_03000A18->timers[i]++;
      c = 14;
    }
    else if (D_03000A18->timers[i] && !(D_030009D8 & 1))
      D_03000A18->timers[i]--;
    n = i + 1;
    t = D_03000A18->timers[i];
    min = (u16)sub_08019558(t, 0xE10);
    min = sub_080195D0(min, 60);
    sec = (u16)sub_08019558(t, 60);
    sec = sub_080195D0(sec, 60);
    sub_0801AF24(D_030005CC, D_0801F554, n, min, sec);
    sub_080006FC(D_030005CC, 0, i + 2, c, 0);
  }
  if (D_03003E4A)
    D_03003E4A--;
}
