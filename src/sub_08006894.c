#include "common.h"

struct G { u8 pad[0x14]; s32 f14; s32 pad18; s32 f1C; s32 f20; s32 pad24; s32 f28; };
struct H { u8 pad[0xC4]; s32 *p; };
extern struct G *D_03000A1C;
extern struct H *D_030032B8;
#define ABS(x) ((x) < 0 ? -(x) : (x))
void sub_08006894(void) {
    struct G *g = D_03000A1C;
    s32 c[4];
    s32 d1[3], d2[3], d3[3];
    struct H *h = D_030032B8;
    s32 t, u;
    s32 *p1, *p2;
    c[0] = h->p[0];
    c[1] = h->p[1];
    c[2] = h->p[2];
    c[3] = h->p[3];
    t = g->f20 - c[0]; p1 = d1; if (t < 0) t = -t; d1[0] = t;
    t = g->f20 - c[2]; p2 = d2; if (t < 0) t = -t; d2[0] = t;
    t = g->f28 - c[1]; if (t < 0) t = -t; p1[2] = t;
    u = g->f28 - c[3]; if (u < 0) u = -u; p2[2] = u;
    if (d1[0] < d2[0]) d3[0] = d1[0]; else d3[0] = -d2[0];
    if (p1[2] < p2[2]) d3[2] = p1[2]; else d3[2] = -p2[2];
    if (ABS(d3[0]) < ABS(d3[2])) g->f14 -= d3[0];
    else g->f1C -= d3[2];
}
