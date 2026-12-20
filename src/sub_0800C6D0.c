#include "common.h"

typedef struct { s32 x, y, z; } V3;
typedef struct { s32 h[3]; } H;
typedef struct { u8 p0[0x20]; V3 pos; u8 p1[0x34]; s32 lim; u8 p2[0x58]; H *hp; } Tgt;
typedef struct {
    u8 p0[0x14]; s32 x14; s32 x18; s32 x1C; s32 x20; u8 p1[4]; s32 x28; u8 p2[0x34]; s32 x60;
    u8 p3[0x44]; Tgt *t;
} Obj;
s32 sub_0800ADC8(s32, s32);
void sub_080048BC(Obj *, void *);
void sub_0800C6D0(Obj *o) {
    Tgt **tp = &o->t;
    V3 v = (*tp)->pos;
    s32 w = v.y + (*tp)->hp->h[2];
    if (sub_0800ADC8(v.x, v.z + 0x400) < (*tp)->lim) {
        o->x1C -= 0x400;
        o->x18 = w;
        sub_080048BC(o, &o->x14);
        o->x60 = sub_0800ADC8(o->x20, o->x28);
    }
    if (sub_0800ADC8(v.x, v.z - 0x400) < (*tp)->lim) {
        o->x1C += 0x400;
        o->x18 = w;
        sub_080048BC(o, &o->x14);
        o->x60 = sub_0800ADC8(o->x20, o->x28);
    }
    if (sub_0800ADC8(v.x + 0x400, v.z) < (*tp)->lim) {
        o->x14 -= 0x400;
        o->x18 = w;
        sub_080048BC(o, &o->x14);
        o->x60 = sub_0800ADC8(o->x20, o->x28);
    }
    if (sub_0800ADC8(v.x - 0x400, v.z) < (*tp)->lim) {
        o->x14 += 0x400;
        o->x18 = w;
        sub_080048BC(o, &o->x14);
        o->x60 = sub_0800ADC8(o->x20, o->x28);
    }
}
