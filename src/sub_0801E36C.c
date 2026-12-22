#include "common.h"

struct Bigint { struct Bigint *next; s32 k; s32 maxwds; s32 sign; s32 wds; u32 x[1]; };
extern struct Bigint *sub_0801DEEC(void *, s32);
extern void sub_0801DF44(void *, struct Bigint *);

// newlib mprec.c _lshift: returns b shifted left by `shift` bits as a new Bigint and frees b.
struct Bigint *sub_0801E36C(void *reent, struct Bigint *b, s32 shift) {
    s32 i, k, wordShift, newWds, k1;
    u32 *x, *x1, *xe, z;
    struct Bigint *result;
    wordShift = shift >> 5;
    k = b->k;
    newWds = wordShift + b->wds + 1;
    for (i = b->maxwds; newWds > i; i <<= 1)
        k++;
    result = sub_0801DEEC(reent, k);
    x1 = result->x;
    for (i = 0; i < wordShift; i++)
        *x1++ = 0;
    x = b->x;
    xe = x + b->wds;
    if ((shift &= 0x1f)) {
        k = 32 - shift;
        z = 0;
        do {
            *x1++ = (*x << shift) | z;
            z = *x++ >> k;
        } while (x < xe);
        *x1 = z;
        if (z)
            ++newWds;
    } else {
        do
            *x1++ = *x++;
        while (x < xe);
    }
    result->wds = newWds - 1;
    sub_0801DF44(reent, b);
    return result;
}
