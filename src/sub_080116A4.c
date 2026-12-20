#include "common.h"

typedef struct { u16 a, b; } Ent;
typedef struct { u8 *base; Ent *ents; u8 *p8; u32 pC; u32 p10; u8 c14; u8 c15; } Obj;
typedef struct { void (*fn)(u8 *); u8 pad[0x44]; } Handler;
extern Handler D_0803158C[];
extern u32 *D_03004078;
extern u8 D_0300407C;
void sub_080116A4(Obj *o, u8 idx) {
    u8 *p;
    u32 c;
    u32 table = (u32)o->ents;
    Ent *e = (Ent *)(idx * 4 + table);
    p = o->base + e->a;
    o->p8 = o->base + e->b;
    o->pC = o->p10;
    o->p10 = 0;
    o->c14 = o->c15;
    o->c15 = idx;
    D_0300407C = 1;
    c = *p++;
    while (c != 0) {
        D_0803158C[c].fn(p);
        p += D_03004078[c];
        c = *p++;
    }
}
