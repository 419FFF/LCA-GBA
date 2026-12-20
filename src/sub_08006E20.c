#include "common.h"

typedef struct { u32 x, y, z; } Vec3;
struct G {
    u8 p0[0xC]; u32 flags; u8 p1[0x14 - 0x10]; u8 b14;
    u8 p2[0x38 - 0x15]; u32 f38; u32 f3c;
    u8 p3[0x15B - 0x40]; u8 b15b; u8 p4[0x160 - 0x15C]; u16 h160; u16 h162;
};
struct H { u8 p0[0x14]; Vec3 a; Vec3 b; };
struct Q { u8 p0[0xC]; Vec3 v; };
struct E { u8 p0[0xC8]; struct Q *q; u8 p1[0x134 - 0xCC]; u8 b134; };
extern struct G *D_03000A18;
extern struct H *D_03000A1C;
extern struct E *D_030032B8;
extern void sub_08017934();
void sub_08006E20(u8 *arg)
{
    struct E *e;
    struct H *h;
    D_03000A18->h162 = 0x1E9 + D_03000A18->b14;
    D_03000A18->h160 = arg[1];
    D_03000A18->b15b = arg[3];
    sub_08017934();
    D_03000A18->f3c = 0;
    D_03000A18->f38 = 0;
    e = D_030032B8;
    if (e->b134 != 0) {
        h = D_03000A1C;
        h->b = e->q->v;
        h->a = h->b;
    }
    D_03000A18->flags |= 0x30;
}
