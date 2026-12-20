#include "common.h"

typedef struct { int c; int s; int e; unsigned int f; } fp_t;
extern void sub_0801A4E4(int *, fp_t *);
extern fp_t *sub_0801A560(fp_t *, fp_t *, fp_t *);
extern int sub_0801A42C(fp_t *);

// Including the definitions for all functions used in the best attempt to ensure completeness.
int sub_0801A708(int a, int b)
{
    fp_t x, y, z;
    sub_0801A4E4(&a, &x);
    sub_0801A4E4(&b, &y);
    y.s ^= 1;
    return sub_0801A42C(sub_0801A560(&x, &y, &z));
}

int sub_0801A6DC(int a, int b)
{
    fp_t x, y, z;
    sub_0801A4E4(&a, &x);
    sub_0801A4E4(&b, &y);
    return sub_0801A42C(sub_0801A560(&x, &y, &z));
}
