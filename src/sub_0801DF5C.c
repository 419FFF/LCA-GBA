#include "common.h"

typedef struct B { int pad0; int k; int max; int pad1; int n; u32 d[1]; } B;
extern B *sub_0801DEEC(void *, int);
extern void sub_0801AE34(void *, void *, int);
extern void sub_0801DF44(void *, B *);
B *sub_0801DF5C(void *ctx, B *b, u32 m, u32 c)
{
    int n = b->n;
    u32 *p = b->d;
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
        if (n >= b->max) {
            B *nb = sub_0801DEEC(ctx, b->k + 1);
            sub_0801AE34((char *)nb + 0xC, (char *)b + 0xC, b->n * 4 + 8);
            sub_0801DF44(ctx, b);
            b = nb;
        }
        b->d[n] = c;
        b->n = ++n;
    }
    return b;
}
