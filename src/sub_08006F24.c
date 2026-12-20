#include "common.h"

struct V { s32 x, y, z; };
struct E { struct V a; s32 p1[2]; struct V b; struct V c; u8 pad[0x98-0x2C]; struct E *next; u8 pad2[0xB4-0x9C]; s32 *owner; u8 pad3[0x127-0xB8]; u8 f127; u8 pad4[0x13A-0x128]; u8 f13A; };
extern struct E *D_030032B0;
extern s32 *D_030032B8;
extern s32 sub_08003528(void *);
extern s32 sub_0800493C(s32, s32);
extern void sub_080115E8(s32, s32);
void sub_08006F24(u8 *arg) {
    struct E *e = D_030032B0;
    s32 *saved = D_030032B8;
    u32 hi = arg[2] << 8;
    u32 v = arg[1];
    v |= hi;
    while (e != 0) {
        if (e->owner == D_030032B8) {
            if (arg[0] == 1) {
                e->a = *(struct V *)((u8 *)e->owner + 0x20);
                e->b = e->a;
                e->c = e->b;
            }
            e->f13A = 0;
            e->owner = 0;
            sub_08004960((u8 *)e);
            if (v != 0) {
                s32 r = sub_08003528((u8 *)e + 0x20);
                s32 q;
                D_030032B8 = (s32 *)r;
                q = r + 0xE4;
                sub_080115E8(q, sub_0800493C(r, v));
                D_030032B8 = saved;
            }
            e->f127 = 1;
            return;
        }
        e = e->next;
    }
}
