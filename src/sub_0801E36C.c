#include "common.h"

struct Big { s32 next; s32 k; s32 maxwds; s32 sign; s32 wds; u32 x[1]; };
extern struct Big *sub_0801DEEC(s32, s32);
extern void sub_0801DF44(s32, struct Big *);

struct Big *sub_0801E36C(s32 a, struct Big *b, s32 sh) {
    s32 i, k, n, n1, k1;
    u32 *x, *x1, *xe, z;
    struct Big *b1;
    n = sh >> 5;
    k = b->k;
    n1 = n + b->wds + 1;
    for (i = b->maxwds; n1 > i; i <<= 1)
        k++;
    b1 = sub_0801DEEC(a, k);
    x1 = b1->x;
    for (i = 0; i < n; i++)
        *x1++ = 0;
    x = b->x;
    xe = x + b->wds;
    if ((sh &= 0x1f)) {
        k = 32 - sh;
        z = 0;
        do {
            *x1++ = (*x << sh) | z;
            z = *x++ >> k;
        } while (x < xe);
        *x1 = z;
        if (z)
            ++n1;
    } else {
        do
            *x1++ = *x++;
        while (x < xe);
    }
    b1->wds = n1 - 1;
    sub_0801DF44(a, b);
    return b1;
}
