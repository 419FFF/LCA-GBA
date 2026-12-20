#include "common.h"

extern void sub_0800431C(s32, u16, s32);
typedef struct { s32 a; u16 *b; } P;
typedef struct { u8 pad[0x50]; s32 v; } A;
extern u16 D_03004020, D_03004022, D_03004024, D_03004026, D_03004028, D_0300402A, D_0300402C;
extern P D_03004044[];
extern P D_0300406C;
extern u16 D_03004074;

void sub_0800FF9C(A *p) {
    u16 i;
    for (i = 0; i < D_03004074; i++) {
        s32 a = D_03004044[i].a;
        if (p->v == D_03004020) sub_0800431C(a, D_03004044[i].b[1], 0x19);
        if (p->v == D_03004022) sub_0800431C(a, D_03004044[i].b[2], 0x19);
        if (p->v == D_03004024) sub_0800431C(a, D_03004044[i].b[3], 0x19);
        if (p->v == D_03004026) sub_0800431C(a, D_03004044[i].b[4], 0x19);
        if (p->v == D_03004028) sub_0800431C(a, D_03004044[i].b[5], 0x19);
        if (p->v == D_0300402A) sub_0800431C(a, D_03004044[i].b[6], 0x19);
        else if (p->v == D_0300402C) sub_0800431C(a, D_03004044[i].b[0], 0x19);
    }
    if (p->v == D_0300402C) sub_0800431C(D_0300406C.a, D_0300406C.b[0], 0x19);
}
