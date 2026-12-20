#include "common.h"

typedef struct { s32 a, b, c; } V3;
typedef struct S { u8 pad[0x20]; V3 pos; u8 p2[0x68-0x2C]; u32 flags; u8 p3[0x88-0x6C]; s32 f88; u8 p4[0x9C-0x8C]; struct S *volatile link; u8 p5[0x122-0xA0]; u8 r; } S;
u8 sub_0800AE04(S *);
void sub_080048BC(S *p, V3 *v) {
    S *q;
    p->pos = *v;
    p->r = sub_0800AE04(p);
    q = p->link;
    if (q != NULL) {
        q->pos.a = p->pos.a;
        q->pos.b = p->f88;
        q->pos.c = p->pos.c;
        q->r = p->r;
        if (p->flags & 0x400)
            p->link->flags |= 0x400;
        else
            p->link->flags &= ~0x400;
    }
}
