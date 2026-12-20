#include "common.h"

typedef struct {s32 a,b;} P;
void sub_08019FB4(s32 *, s32 *);
void sub_080197D8(P *, s32 *);

// Function body for sub_0801A0B4
void sub_0801A0B4(P a, P c) {
    s32 x[5], y[5];
    sub_080197D8(&a, x);
    sub_080197D8(&c, y);
    sub_08019FB4(x, y);
}
