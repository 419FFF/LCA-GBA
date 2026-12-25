#include "common.h"

/* Decompiled newlib dtoa big-integer helper (__multadd): computes b = b * m + c,
 * growing the bigint through the arena when the multiply leaves a final carry. */
struct Bigint {
    struct Bigint *next; /* 0x00 */
    int k;               /* 0x04: size class */
    int maxwds;          /* 0x08: allocated word count */
    int sign;            /* 0x0C */
    int wds;             /* 0x10: used word count */
    u32 x[1];            /* 0x14: words, least significant first */
};
extern struct Bigint *sub_0801DEEC(void *, int);     /* __Balloc: allocate a bigint of size class k */
extern void memcpy(void *, void *, int);
extern void sub_0801DF44(void *, struct Bigint *);   /* __Bfree: return a bigint to the arena */

struct Bigint *sub_0801DF5C(void *ctx, struct Bigint *b, u32 m, u32 c)
{
    int n = b->wds;
    u32 *p = b->x;
    int i = 0;
    do {
        u32 w = *p;
        u32 lo = (w & 0xFFFF) * m + c;
        u32 hi = (w >> 16) * m + (lo >> 16);
        c = hi >> 16;
        *p++ = (hi << 16) + (lo & 0xFFFF);
        i++;
    } while (i < n);
    if (c != 0) {
        if (n >= b->maxwds) {
            struct Bigint *nb = sub_0801DEEC(ctx, b->k + 1);
            memcpy((char *)nb + 0xC, (char *)b + 0xC, b->wds * 4 + 8);
            sub_0801DF44(ctx, b);
            b = nb;
        }
        b->x[n] = c;
        b->wds = ++n;
    }
    return b;
}
