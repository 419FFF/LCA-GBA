#include "common.h"

struct V { s32 x, y, z; };
struct A { u8 pad[0x20]; struct V pos; u8 pad2[0xE4 - 0x2c]; };
struct B { u8 pad[0x34]; u16 f34; };
struct P { u8 a; u8 b; };
extern struct B *D_03000A18;
extern struct A *D_030032B8;
extern struct A *D_03000A1C;
extern void sub_080116A4(void *, u8);
void sub_08008D10(struct P *p) {
    if (D_03000A18->f34 == 0) {
        struct A *a = D_030032B8;
        struct V v1, v2;
        s32 d, t, sum;
        v1 = a->pos;
        v2 = D_03000A1C->pos;
        d = v2.x - v1.x;
        if (d < 0) d = -d;
        t = v2.y - v1.y;
        if (t < 0) t = -t;
        d += t;
        t = v2.z - v1.z;
        if (t < 0) t = -t;
        sum = d + t;
        if (sum < (p->a << 8))
            sub_080116A4((u8 *)a + 0xE4, p->b);
    }
}
