#include "common.h"

typedef struct { int c; int s; int e; unsigned int f; } fp_t;
extern void sub_0801A4E4(int *, fp_t *);
extern fp_t *sub_0801A560(fp_t *, fp_t *, fp_t *);
extern int sub_0801A42C(fp_t *);
extern int sub_0801A98C(fp_t *, fp_t *);

// Function body for sub_0801AA70
int sub_0801AA70(int a, int b)
{
    fp_t x, y;
    sub_0801A4E4(&a, &x);
    sub_0801A4E4(&b, &y);
    return sub_0801A98C(&x, &y);
}
