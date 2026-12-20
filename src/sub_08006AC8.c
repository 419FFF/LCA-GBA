#include "common.h"

struct A { u8 a; u8 b; u8 c; };
struct B { u8 pad[0x78]; u32 v[12]; u32 *p; };
extern u32 *D_030001C8;
extern u32 *D_030001C4;
extern struct B *D_030032B8;
void sub_08006AC8(struct A *r) {
    switch (r->c) {
    case 0:
        D_030001C4[r->a] = D_030032B8->v[r->b];
        break;
    case 1:
        D_030001C4[r->a] = D_030001C4[r->b];
        break;
    case 2:
        D_030001C4[r->a] = D_030001C8[r->b];
        break;
    case 3: {
        struct B *p = (struct B *)D_030032B8->p;
        if (p != 0)
            D_030001C4[r->a] = p->v[r->b];
        break;
    }
    }
}
