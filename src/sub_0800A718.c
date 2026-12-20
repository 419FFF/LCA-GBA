#include "common.h"

typedef struct { u8 pad[0x28]; u8 c[4]; u32 e, f, g, h; } O;
typedef struct { u8 pad[0x17C]; u32 base; u8 pad2[0xC]; u32 *arr; } G;
extern G *D_03000A18;
void sub_0800A718(u8 i) {
    O tmp;
    O *o = (O *)(D_03000A18->base + D_03000A18->arr[i]);
    u8 *s, *d;
    u32 b;
    b = o->c[0];
    s = &o->c[1]; d = &tmp.c[0];
    *d = b;
    b = *s++; *++d = b;
    b = *s++; *++d = b;
    b = *s; *++d = b;
    tmp.e = o->e;
    tmp.f = o->f;
    tmp.g = o->g;
    b = o->h;
    tmp.h = b;
}
