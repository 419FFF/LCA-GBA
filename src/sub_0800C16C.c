#include "common.h"

typedef struct { u8 pad0[0xC]; u32 c; u8 pad10[4]; u8 a14; u8 a15; u8 pad16[4]; u8 st; } S;
typedef struct { u8 pad[0x138]; u8 f; } O;
extern O *sub_08003528(s32);
extern void sub_08004924(O *, void *);
extern void sub_0800BD48(void);
extern void sub_0800BF50(void);
extern s32 sub_080195D0(u8, u8);
extern void sub_0801AE94(void *, s32, s32);
extern void sub_0800B314(void);
extern void sub_0800B804(void);
extern void sub_0800BA8C(void);
extern void sub_0800C064(void);
extern u8 D_03003E46, D_03003E47, D_03003E48, D_03003FB0, D_03003FB1, D_03005EDD;
extern u8 D_03003FB2[];
extern u8 D_03003E4C[];
extern u16 D_03003E4A;
extern S *D_03000A18;

static inline void Clear(void *dst, s32 size)
{
  sub_0801AE94(dst, 0, size);
}

static inline void SpawnB314(void)
{
  O *o = sub_08003528(0);
  sub_08004924(o, sub_0800B314);
  o->f = 4;
}

static inline void SpawnC064(void)
{
  O *o = sub_08003528(0);
  sub_08004924(o, sub_0800C064);
  o->f |= 4;
}

void sub_0800C16C(void)
{
  S *s;
  O *o;

  D_03003E47 = (D_03003E46 = 0x28);
  D_03003E48 = 0x78;
  D_03003E4A = 0;
  sub_0801AE94(D_03003FB2, 0, 12);
  D_03003FB0 = (D_03003FB1 = 0);
  s = D_03000A18;
  switch (s->st)
  {
    case 1:
      D_03005EDD = 0;
      s->a15 = sub_080195D0(s->a14, 3);
      o = sub_08003528(0);
      o->f = 4;
      sub_08004924(o, sub_0800BA8C);
      o = sub_08003528(0);
      o->f = 4;
      sub_08004924(o, sub_0800B804);
      sub_0800BD48();
      SpawnB314();
      Clear(D_03003E4C, 0x164);
      sub_0800BF50();
      break;
    case 5:
      s->c &= ~0x200;
      D_03005EDD = 0;
      o = sub_08003528(0);
      o->f = 4;
      sub_08004924(o, sub_0800B804);
      sub_0800BF50();
      SpawnC064();
      break;
  }
}
