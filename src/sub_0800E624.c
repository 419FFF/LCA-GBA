#include "common.h"

typedef struct { s32 x, y, z; } V3;
typedef struct P P;
struct P {
  u8 p0[0x20]; V3 pos; V3 vel; u8 p38[0x28]; s32 unk60; u8 p64[0x28]; V3 *dirs;
  u8 p90[0x18]; P *unkA8; u8 pAC[0x10]; s32 *hitbox;
  u8 pC0[0x24]; s32 unkE4; u8 pE8[0x14]; u16 unkFC; u16 keys; u16 timer; u16 unk102; u8 p104[6]; u16 unk10A;
  u8 p10C[0x23]; u8 unk12F; u8 unk130; u8 unk131; u8 unk132; u8 p133[4]; u8 unk137; u8 p138[5]; u8 unk13D; s8 dir;
};
typedef struct { s16 speed; s16 jump; u16 time; u16 pad; } Ent;
typedef struct { u8 p0[0x1A]; u8 mode; u8 p1B[0x185]; u8 *dirTbl; } G;
typedef struct { s32 unk0; u8 p4[0x1C0]; s32 unk1C4; } S1C4;
typedef struct { u8 p0[0x2C]; s32 unk2C; } S1C8;
extern Ent D_08031468[];
extern G *D_03000A18;
extern S1C4 *D_030001C4;
extern S1C8 *D_030001C8;
extern P *D_030032B8;
extern void sub_0800431C(P *, int, int);
extern P *sub_08003528(V3 *);
extern int sub_0800493C(P *, int);
extern void sub_080115E8(void *, int);
extern void sub_0800C6D0(P *);

#define MOVE(n) \
  sub_0800431C(p, 0x13, 0x80); \
  p->dir = D_03000A18->dirTbl[n]; \
  p->vel.x += p->dirs[p->dir].x * speed / 256; \
  p->vel.z += p->dirs[p->dir].z * speed / 256

void sub_0800E624(P *p)
{
  Ent *e = &D_08031468[p->unk13D];
  int speed = e->speed;

  if ((p->unkFC & 2) && !p->unk130 && p->unk10A && !D_030001C4->unk1C4) {
    D_030001C8->unk2C += 5;
    p->unk102 = 0;
    p->unk130 = 1;
    sub_0800431C(p, 0x18, 0x33);
  }
  if (p->unk12F && p->unk130) {
    p->vel.z = 0;
    p->vel.x = 0;
  }
  if (p->unk12F) {
    if (p->unk130)
      goto after;
    if ((p->keys & 0x150) == 0x50) {
      MOVE(4);
    } else if ((p->keys & 0x190) == 0x90) {
      MOVE(5);
    } else if ((p->keys & 0x1A0) == 0xA0) {
      MOVE(6);
    } else if ((p->keys & 0x160) == 0x60) {
      MOVE(7);
    } else if ((p->keys & 0x140) == 0x40) {
      MOVE(0);
    } else if ((p->keys & 0x110) == 0x10) {
      MOVE(1);
    } else if ((p->keys & 0x180) == 0x80) {
      MOVE(2);
    } else if ((p->keys & 0x120) == 0x20) {
      MOVE(3);
    } else {
      sub_0800431C(p, 0x14, 0xC);
    }
    if (p->unk131)
      sub_0800431C(p, 0x15, 0x66);
    goto tail;
  }
  if (!p->unk130) {
    if ((p->keys & 0x150) == 0x50) {
      MOVE(4);
    } else if ((p->keys & 0x190) == 0x90) {
      MOVE(5);
    } else if ((p->keys & 0x1A0) == 0xA0) {
      MOVE(6);
    } else if ((p->keys & 0x160) == 0x60) {
      MOVE(7);
    } else if ((p->keys & 0x140) == 0x40) {
      MOVE(0);
    } else if ((p->keys & 0x110) == 0x10) {
      MOVE(1);
    } else if ((p->keys & 0x180) == 0x80) {
      MOVE(2);
    } else if ((p->keys & 0x120) == 0x20) {
      MOVE(3);
    }
  }
after:
  if (p->timer) {
    p->timer--;
    p->vel.y += e->jump;
  }
  if (!(p->keys & 1))
    p->timer = 0;
tail:
  if (p->unk130) {
    if (p->unk137) {
      V3 v = p->pos;
      s32 *box = p->hitbox;
      P *n;
      v.x += box[1];
      v.y += box[2];
      v.z += box[3];
      n = sub_08003528(&v);
      D_030032B8 = n;
      n->unk60 = p->unk60;
      n->unkA8 = p;
      n->dir = p->dir;
      if (D_03000A18->mode == 5)
        sub_080115E8(&D_030032B8->unkE4, sub_0800493C(D_030032B8, 0x180));
      else
        sub_080115E8(&D_030032B8->unkE4, sub_0800493C(D_030032B8, p->unk10A));
      sub_0800C6D0(D_030032B8);
      D_030032B8 = p;
    }
    if (p->unk132)
      p->unk130 = 0;
  }
}
