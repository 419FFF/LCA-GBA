#include "common.h"

struct E { s32 a, b, c; };
struct T { u8 *base; u32 scale; };
struct N { s32 p0, p4, p8, pC, p10, p14, p18, p1C, p20, p24, p28, p2C, p30; };
extern struct T D_03005D84;
extern s32 D_030047DC[];
extern struct N *sub_08017478(s32);
extern s32 sub_08019358(s32, s32);
void sub_0801835C(s32 idx, u32 s, s32 k) {
    struct N *n = sub_08017478(k);
    if (n != 0) {
        struct E *e;
        s32 base;
        s32 c;
        u8 *b;
        n->p24 = k;
        b = D_03005D84.base;
        e = (struct E *)(idx * 12 + (s32)b);
        base = (s32)b + e->a;
        n->p4 = base;
        n->p20 = base;
        n->p14 = base + e->b;
        n->pC = 0;
        n->p18 = 0;
        c = e->c;
        n->p2C = c;
        n->p10 = sub_08019358(c << 12, D_030047DC[1]) << 4;
        n->p30 = s;
        n->p8 = (D_03005D84.scale * s) >> 8;
        n->p1C = (D_03005D84.scale * s) >> 8;
        n->p28 = 0;
        n->p0 = 0;
    }
}
