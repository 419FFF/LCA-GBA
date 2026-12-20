#include "common.h"

struct E { u8 pad[0x28]; u8 a, b, c, d; u32 e, f, g, h; };
struct G { u8 pad[0x14]; u8 x; u8 pad2[0x167]; struct E *tbl; u8 pad3[0x0c]; struct E **idx; };
extern struct G *D_03000A18;
s32 sub_08000410(u16, u8);
s32 sub_0800A774(u8 n) {
    struct E l;
    struct G *g = D_03000A18;
    struct E *p = (struct E *)((u8 *)g->tbl + (u32)g->idx[n]);
    u8 x = g->x;
    u8 a, z;
    u8 *next;
    a=p->a; next=&p->b; l.a=a;
    a=*next; next=&p->c; l.b=a;
    a=*next; next=&p->d; l.c=a;
    z=*next; l.d=z;
    l.e = p->e; l.f = p->f; l.g = p->g; l.h = p->h;
    return sub_08000410(l.h, x);
}
