#include "common.h"

typedef struct Q { u8 p[0x78]; u32 r[8]; } Q;
typedef struct P { u8 p[0x78]; u32 r[8]; u8 p2[0xA8-0x98]; Q *o; } P;
extern P *D_030032B8;
extern u32 *D_030001C4, *D_030001C8;
void sub_08006CC8(u8 *c)
{
    P *s = D_030032B8;
    Q *d = s->o;
    if (d == 0) return;
    switch (c[2]) {
    case 0:
        d->r[c[0]] = s->r[c[1]];
        break;
    case 1:
        d->r[c[0]] = D_030001C4[c[1]];
        break;
    case 2:
        d->r[c[0]] = D_030001C8[c[1]];
        break;
    case 3:
        d->r[c[0]] = d->r[c[1]];
        break;
    }
}
