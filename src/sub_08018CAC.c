#include "common.h"

typedef struct { u32 x0; u32 x4; u32 x8; u8 xC; u8 xD; s8 xE; s8 xF; u8 pad[0x6C]; u8 data[1]; } Src;
typedef struct {
    u32 f0; u8 *f4; u32 f8; u32 fC; u32 f10; s32 f14; s32 f18; u32 f1C; Src *f20;
    u32 f24; s32 f28; s32 f2C; s32 f30; u32 f34; s32 f38; s32 f3C;
    u8 pad40[0x18]; u32 f58; u32 f5C; u32 f60; u32 f64; u32 f68; u32 f6C; u32 f70; u32 f74; u32 f78;
} Obj;
typedef struct { u8 pad[0x44]; Src **tbl; } Glob;
typedef struct { u32 a; u32 b; u32 c; u32 d; } Arg;
extern Glob D_03005BC4;

void sub_08018CAC(Obj *o, Arg *arg) {
    s32 idx = arg->b;
    u32 d = arg->d;
    u32 a = arg->a;
    if (idx != 0) {
        Src *s;
        u8 *base;
        u32 t;
        s = o->f20 = D_03005BC4.tbl[idx - 1];
        base = s->data;
        o->f38 = s->xC;
        t = s->xD;
        o->f3C = (t >> 1) - 0x40;
        o->f0 |= 0x10;
        t = s->x8;
        o->f14 = (s32)(base + (t != 0 ? s->x4 + t : s->x0));
        o->f18 = s->x8;
        o->f2C = s->xF;
        if (a != 0) {
            if (d != 3 && d != 5) {
                o->f4 = base;
                o->fC = 0;
                o->f30 = s->xE;
            }
        } else {
            o->f58 = 0xFFFF;
            o->f5C = a;
            o->f68 = 0x40;
            o->f60 = a;
            o->f64 = a;
            o->f6C = a;
            o->f78 = 0x20;
            o->f70 = a;
            o->f74 = a;
        }
    } else if (a != 0 && a != 0x61 && d == 0) {
        o->f4 = o->f20->data;
        o->fC = d;
    }
}
