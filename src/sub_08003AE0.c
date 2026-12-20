#include "common.h"

struct O;
struct P { u8 pad[0xB8]; struct O *c; };
struct O {
    u8 p0[0x20]; s32 a20; u8 p1[4]; s32 a28; u8 p2[0x38]; u32 flags; u8 p3[0x40]; struct P *a8; u8 p4[0xC]; struct O *b8;
};
struct E { s32 v; struct O *o; };
extern struct E *D_030032C8;
extern u16 D_03003D1E;

void sub_08003AE0(void) {
    u16 i;
    for (i = 0; i < D_03003D1E; i++) {
        struct O *o = D_030032C8[i].o;
        s32 r;
        if (o->flags & 0x20) {
            struct O *t = o->a8->c;
            if (t != NULL) {
                if (t->flags & 0x2000000)
                    r = o->a28 - o->a20;
                else
                    r = t->a28 - t->a20 - 2;
            } else
                r = o->a28 - o->a20;
            D_030032C8[i].v = r + 1;
        } else {
            struct O *t = o->b8;
            if (t != NULL)
                r = t->a28 - t->a20 - 2;
            else
                r = o->a28 - o->a20;
            D_030032C8[i].v = r;
        }
    }
}
