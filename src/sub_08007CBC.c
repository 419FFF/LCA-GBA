#include "common.h"

struct Q { u8 p[0x125]; u8 f125; };
struct G {
    u8 p0[0xA0]; struct Q *a0; struct Q *a4; u8 p1[0x3C]; u8 e4[0x40]; u8 f124;
};
struct H { u8 p[0x1A]; u8 f1a; };
struct A { u8 a; u8 b; };
extern struct H *D_03000A18;
extern struct G *D_030032B8;
extern void sub_080116A4(void *, u8);

void sub_08007CBC(struct A *arg) {
    struct A *p = arg;
    if (D_03000A18->f1a != 5) {
        if (D_030032B8->a0 != NULL)
            D_030032B8->f124 |= D_030032B8->a0->f125;
        if (D_030032B8->a4 != NULL)
            D_030032B8->f124 |= D_030032B8->a4->f125;
        if (D_030032B8->f124 & arg->a)
            sub_080116A4(D_030032B8->e4, arg->b);
    } else {
        if (D_030032B8->f124 == p->a)
            sub_080116A4(D_030032B8->e4, p->b);
    }
}
