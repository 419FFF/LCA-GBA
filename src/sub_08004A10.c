#include "common.h"

typedef struct { s32 x, y, z; } V;
struct A { u8 pad[0xC]; s32 x; s32 y; };
struct B { u8 pad[0x38]; s32 x; s32 y; };
extern struct B *D_03000A18;
extern V D_0801F548;
u8 sub_08004A10(struct A *a) {
    V d;
    s32 dx, dz, s;
    d.x = a->x - D_03000A18->x;
    d.z = a->y - D_03000A18->y;
    dx = d.x - D_0801F548.x;
    if (dx < 0) dx = -dx;
    dz = d.z - D_0801F548.z;
    if (dz < 0) dz = -dz;
    s = (dx + dz) >> 2;
    if (s > 0x3F) s = 0x3F;
    return 0x3F - s;
}
