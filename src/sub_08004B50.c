#include "common.h"

struct A { u8 a; u8 b; u8 c; u8 d; };
struct G { u8 pad[348]; u8 f; };
extern u16 D_03003FCC[];
extern void *D_030032B8;
extern struct G *D_03000A18;
extern void sub_0800732C(struct A *);
void sub_08004B50(void *p, u16 x, u16 y) {
    struct A s;
    if (D_03003FCC[x] == 0) {
        D_030032B8 = p;
        D_03000A18->f = 0x61;
        s.a = 0;
        s.b = x + y;
        sub_0800732C(&s);
        D_03003FCC[x] = 900;
    }
}
