#include "common.h"

typedef struct { s32 a, b, c; } El;
typedef struct {
    u8 pad0[0x44];
    s32 x44;
    s32 x48;
    s32 x4C;
    u8 pad50[0x64 - 0x50];
    u32 x64;
    u8 pad68[0x70 - 0x68];
    s32 x70;
    u8 pad74[0x8C - 0x74];
    El *x8C;
    u8 pad90[0xD8 - 0x90];
    void *xD8;
    u8 padDC[0x102 - 0xDC];
    u16 x102;
    u8 pad104[0x114 - 0x104];
    s16 x114;
    u8 pad116[0x126 - 0x116];
    u8 x126;
    u8 pad127;
    u8 x128;
    u8 pad129[0x130 - 0x129];
    u8 x130;
    u8 pad131[0x13D - 0x131];
    u8 x13D;
    u8 x13E;
} O;
typedef struct {
    u8 pad0[8];
    u32 x8;
    u8 pad0c[0x34 - 0xC];
    u16 x34;
} G;
extern O *D_03000A1C;
extern G *D_03000A18;
extern void sub_08004924(void *, void *);
extern void sub_08005E64(void);
extern void sub_0801835C(s32, s32, s32);
extern f64 sub_08019B84(f64, f64);
extern s32 sub_0801A324(f64);

void sub_0800694C(void) {
    O *o = D_03000A1C;
    s8 v = o->x13E;
    G *g = D_03000A18;
    u32 k;
    s32 id;
    if (g->x8 & 8) return;
    if ((o->x64 & 0x2000000) && o->x114 != 0) return;
    k = g->x34;
    if (k != 0) return;
    if (o->xD8 == sub_08005E64) return;
    v = v + 4;
    if (v > 7) v -= 8;
    o->x44 = sub_0801A324(sub_08019B84(sub_08019B84((f64)o->x8C[v].a, 128.0), 0.00390625));
    o->x4C = sub_0801A324(sub_08019B84(sub_08019B84((f64)o->x8C[v].c, 128.0), 0.00390625));
    o->x48 = -0x280;
    o->x126 = 2;
    o->x70 = (s32)o->xD8;
    o->x128 = k;
    o->x130 = k;
    o->x102 = k;
    sub_08004924(o, sub_08005E64);
    switch (o->x13D) {
    case 1:
        id = 0x3C;
        goto call;
    case 2:
        id = 0x3B;
        goto call;
    case 0:
    case 3:
        id = 0x3A;
    call:
        sub_0801835C(id, 0x3F, 0);
        break;
    case 4:
        sub_0801835C(0x3C, 0x3F, 0);
        break;
    }
}
