#include "common.h"

typedef struct { u32 x, y, z; } Vec3;
struct P { u32 pad; u32 a, b, c; };
struct E {
    u8 p0[0x20]; Vec3 pos;
    u8 p1[0x64 - 0x2C]; u32 flags;
    u8 p2[0xA8 - 0x68]; struct E *parent;
    u8 p3[0xBC - 0xAC]; struct P *off;
    u8 p4[0xD0 - 0xC0]; u32 d0;
    u8 p5[0xE4 - 0xD4]; u8 e4[0x13E - 0xE4]; u8 b;
};
extern struct E *D_030032B8;
extern struct E *sub_08003528(Vec3 *);
extern void *sub_0800493C(void *, u16);
extern void sub_080115E8(void *, void *);

void sub_08007A0C(u8 *arg0)
{
    struct E *old = D_030032B8;
    Vec3 pos = old->pos;
    u16 id = (arg0[1] << 8) | arg0[0];
    struct E *obj;
    if (old->d0 != 0) {
        pos.x += old->off->a;
        pos.y += old->off->b;
        pos.z += old->off->c;
    }
    obj = sub_08003528(&pos);
    D_030032B8 = obj;
    obj->flags |= 0x40;
    obj->parent = old;
    obj->b = old->b;
    sub_080115E8(D_030032B8->e4, sub_0800493C(D_030032B8, id));
    D_030032B8 = old;
}
