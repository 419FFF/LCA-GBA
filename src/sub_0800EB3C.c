#include "common.h"

typedef struct { s32 x, y, z; } V3;
typedef struct P P;
struct P {
  V3 a; u8 p0C[8]; V3 b; V3 pos; V3 vel; u8 p38[0x2C]; u32 flags; u8 p68[8]; s32 unk70;
  u8 p74[0x18]; V3 *dirs; u8 p90[0x10]; P *unkA0; P *unkA4; P *unkA8; u8 pAC[0x10]; V3 *hitbox;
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
extern void sub_0801835C(int, int, int);
extern void sub_0800431C(P *, int, int);
extern P *sub_08003528(V3 *);
extern int sub_0800493C(P *, int);
extern void sub_080115E8(void *, int);

#define ADD() \
  p->vel.x += p->dirs[p->dir].x * speed / 256; \
  p->vel.z += p->dirs[p->dir].z * speed / 256
#define STOP(n) \
  sub_0800431C(p, 0, 0x33); \
  p->dir = D_03000A18->dirTbl[n]; \
  p->unk130 = 0; \
  ADD()
#define MOVE(n) \
  p->dir = D_03000A18->dirTbl[n]; \
  ADD()

void sub_0800EB3C(P *p)
{
  int flag = 0;
  Ent *e = &D_08031468[p->unk13D];
  int speed = e->speed;
  P *n;

  if ((p->unkFC & 1) && p->unk12F && !p->unkA4) {
    D_030001C8->unk2C += 5;
    p->timer = e->time;
    p->unk12F = 0;
    p->unk102 = 0;
    p->unk130 = 0;
    sub_0801835C(0x33, 0x3F, 0);
  }
  if (D_03000A18->mode == 5) {
    if ((p->unkFC & 2) && !p->unk130 && !D_030001C4->unk1C4 && p->unk10A && !(p->flags & 0x100)) {
      D_030001C8->unk2C += 5;
      p->unk102 = 0;
      p->unk130 = 1;
      sub_0800431C(p, 0x9F, 0x66);
      p->unk102 = 0;
      p->vel.z = 0;
      p->vel.x = 0;
      p->unk70 = 0;
    }
  } else {
    if ((p->unkFC & 2) && !p->unk130 && !D_030001C4->unk1C4) {
      D_030001C8->unk2C += 5;
      p->unk102 = 0;
      p->unk130 = 1;
      sub_0800431C(p, 0x9F, 0x66);
      p->unk102 = 0;
      p->vel.z = 0;
      p->vel.x = 0;
      p->unk70 = 0;
    }
  }
  if (p->unk130) {
    if (p->unk137) {
      flag = 1;
      sub_0801835C(0x34, 0x3F, 0);
      n = sub_08003528(&p->pos);
      D_030032B8 = n;
      n->unkA8 = p;
      n->pos.x += p->hitbox->y;
      n->pos.y += p->hitbox->z;
      n->pos.z += p->hitbox[1].x;
      n->a = n->pos;
      n->b = n->a;
      D_030032B8->vel = p->vel;
      D_030032B8->dir = p->dir;
      if (D_03000A18->mode == 5) {
        if (p->unk10A && !(p->flags & 0x100)) {
          sub_080115E8(&D_030032B8->unkE4, sub_0800493C(D_030032B8, 0x274));
          D_030001C4->unk0 = p->unk10A = 0;
        }
      } else {
        sub_080115E8(&D_030032B8->unkE4, sub_0800493C(D_030032B8, 0x2F));
      }
      D_030032B8 = p;
    }
    if (p->unk132)
      p->unk130 = 0;
  } else {
    flag = 1;
  }
  if (p->unk12F) {
    if (!flag)
      return;
    if ((p->keys & 0x150) == 0x50) {
      STOP(4);
    } else if ((p->keys & 0x190) == 0x90) {
      STOP(5);
    } else if ((p->keys & 0x1A0) == 0xA0) {
      STOP(6);
    } else if ((p->keys & 0x160) == 0x60) {
      STOP(7);
    } else if ((p->keys & 0x140) == 0x40) {
      STOP(0);
    } else if ((p->keys & 0x110) == 0x10) {
      STOP(1);
    } else if ((p->keys & 0x180) == 0x80) {
      STOP(2);
    } else if ((p->keys & 0x120) == 0x20) {
      STOP(3);
    } else {
      if (!p->unk130)
        sub_0800431C(p, 1, 0xC);
    }
    if (p->unk131)
      sub_0800431C(p, 0x24, 0x19);
  } else {
    if (!flag)
      return;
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
    if (p->timer) {
      p->timer--;
      p->vel.y += e->jump;
      if (p->unkA0 && p->unkA0->vel.y < 0)
        p->vel.y += p->unkA0->vel.y / 4;
    }
    if (!(p->keys & 1))
      p->timer = 0;
    if (!p->unk130) {
      if (p->vel.y < 0)
        sub_0800431C(p, 0x25, 0x33);
      if (p->vel.y > 0)
        sub_0800431C(p, 0x26, 0x33);
    }
  }
}
