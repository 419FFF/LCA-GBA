#include "common.h"

typedef struct { u8 p0[0x64]; u32 flags; } Sub;
typedef struct { u8 p0[0x90]; Sub *unk90; u8 p94[0x68]; u16 flags; u8 pFE[0xC]; u16 unk10A; u8 p10C[0x23]; u8 unk12F; u8 p130; u8 unk131; u8 p132[0xB]; u8 unk13D; } Obj;
typedef struct { u8 p0[0x1C0]; s32 unk1C0; s32 unk1C4; } Glob;
struct Msg { u32 a:8; u32 b:8; u32 c:16; };
extern u8 sub_08000DC8(void);
extern u8 sub_080195D0(u8, u32);
extern void sub_0800732C(struct Msg *);
extern Glob *D_030001C4;
extern u8 *D_03000A18;
extern Obj *D_03000A1C;
extern Obj *D_030032B8;
extern u16 D_03003FCC[];

static inline void Send(Obj *o, u8 r, int slot)
{
  struct Msg m;
  D_030032B8 = o;
  D_03000A18[0x15C] = 0x61;
  m.a = 0;
  m.b = r + slot;
  sub_0800732C(&m);
}

static inline void Play(Obj *o, u8 r, int slot)
{
  if (D_03003FCC[slot] == 0) {
    Send(o, r, slot);
    D_03003FCC[slot] = 900;
  }
}

#define PlayHurt(o, r) \
  if ((o->flags & 2) && o->unk10A == 0 && D_030001C4->unk1C4 == 0) \
    Play(o, r, 0);

#define PlayPickup(o, r) \
  if (D_030001C4->unk1C0) { \
    Play(o, r, 6); \
    D_030001C4->unk1C0 = 0; \
  }

void sub_08003020(void)
{
  u32 r = sub_080195D0(sub_08000DC8(), 3);
  Obj *o = D_03000A1C;
  u16 i;
  if (o) {
    switch (o->unk13D) {
    case 0:
      PlayPickup(o, r);
      break;
    case 1:
      PlayHurt(o, r);
      if (o->flags & 1)
        Play(o, r, 9);
      break;
    case 2:
      if (o->unk131 && o->unk12F && o->unk90 && (o->unk90->flags & 0x1000000))
        Play(o, r, 3);
      PlayHurt(o, r);
      PlayPickup(o, r);
      break;
    case 3:
      PlayHurt(o, r);
      PlayPickup(o, r);
      break;
    case 4:
      PlayHurt(o, r);
      PlayPickup(o, r);
      break;
    }
    for (i = 0; i <= 11; i++)
      if (D_03003FCC[i])
        D_03003FCC[i]--;
  }
}
