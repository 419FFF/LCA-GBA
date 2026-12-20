#include "common.h"

typedef struct Obj {
    u8 pad0[0x20];
    s32 x20;
    s32 x24;
    u8 pad28[0x70 - 0x28];
    s32 x70;
    u8 pad74[0x102 - 0x74];
    u16 x102;
    u8 pad104[0x128 - 0x104];
    u8 x128;
    u8 pad129[3];
    u8 x12C;
    u8 pad12D[0x138 - 0x12D];
    u8 x138;
} Obj;
typedef struct {
    u8 pad0[0x13];
    u8 x13;
    u8 pad14[0x36 - 0x14];
    u16 x36;
    s32 x38;
    s32 x3C;
    u8 pad40[0x1B8 - 0x40];
    s32 x1B8;
} G;
extern s32 sub_08000DC8(void);
extern Obj *sub_08003528(s32);
extern void sub_0800431C(Obj *, s32, s32);
extern void sub_08004924(Obj *, void (*)(void));
extern void sub_08015310(void);
extern s32 sub_080195D0(u8, u8);
extern s32 D_0300651C;
extern Obj *D_030042F0[];
extern s32 *D_030001C4;
extern G *D_03000A18;
extern s16 D_030032B6;
extern u8 D_03006521;
extern u8 D_03006523;
extern u16 D_03006528;
extern u16 D_0300652A;
inline u8 inline_fn(s32 a, int b)
{
  return sub_080195D0(a, b);
}

void sub_08014B1C(void) {
    u16 i;
    u16 a, b;
    u16 idx;
    Obj *o;
    Obj *p;
    G *g;
    idx = 0x65;
    D_0300651C = 4;
    a = 8;
    for (i = 0; i <= 6; i++) {
        o = sub_08003528(0);
        o->x20 = a;
        o->x24 = 0x80;
        sub_0800431C(o, 0xBE, 0x1E);
        o->x128 = 0xC;
        o->x70 = i;
        o->x102 = inline_fn(sub_08000DC8(), o->x12C) << 8;
        a += 0x20;
        o->x138 |= 4;
        D_030042F0[i] = o;
    }
    b = 0;
    for (i = 0; i <= 4; i++) {
        p = sub_08003528(0);
        p->x20 = i * 0x28 + 0x28;
        p->x24 = 0x35;
        p->x70 = b++;
        sub_08004924(p, sub_08015310);
        p->x128 = 0xD;
        p->x138 |= 4;
    }
    for (i = 0; i <= 4; i++) {
        D_03006528 += D_030001C4[idx];
        D_0300652A += D_030001C4[idx + 1];
        idx += 2;
    }
    D_030032B6 = 0;
    g = D_03000A18;
    g->x3C = 0;
    g->x38 = 0;
    g->x1B8 = 0;
    g->x13 = 0xF;
    D_03000A18->x36 = 0;
    D_03006523 = 0;
    D_03006521 = 0;
}
