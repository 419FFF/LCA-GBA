#include "common.h"

typedef struct { u32 pad[4]; s32 n; u32 d[1]; } Big;
s32 sub_0801E40C(Big *a, Big *b) {
    s32 n, i;
    u32 *pa, *pb, *x, *y;
    u32 p, q;
    i = a->n;
    n = b->n;
    i -= n;
    if (i != 0) return i;
    pa = a->d;
    x = pa + n;
    pb = b->d;
    y = pb + n;
    do {
        x--; y--;
        p = *x; q = *y;
        if (p != q) {
            s32 r = 1;
            if (p < q) r -= 2;
            return r;
        }
    } while (x > pa);
    return 0;
}
