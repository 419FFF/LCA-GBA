#include "common.h"

typedef struct { u32 cls; s32 sign; s32 exp; u32 lo; u32 hi; } FP;
static inline int isnan_(FP *x) { return x->cls <= 1; }
static inline int isinf_(FP *x) { return x->cls == 4; }
static inline int iszero_(FP *x) { return x->cls == 2; }

s32 sub_08019FB4(FP *a, FP *b) {
    if (isnan_(a) || isnan_(b)) return 1;
    if (isinf_(a) && isinf_(b)) return b->sign - a->sign;
    if (isinf_(a)) return a->sign ? -1 : 1;
    if (isinf_(b)) return b->sign ? 1 : -1;
    if (iszero_(a) && iszero_(b)) return 0;
    if (iszero_(a)) return b->sign ? 1 : -1;
    if (iszero_(b)) return a->sign ? -1 : 1;
    if (a->sign != b->sign) return a->sign ? -1 : 1;
    if (a->exp > b->exp) return a->sign ? -1 : 1;
    if (a->exp < b->exp) return a->sign ? 1 : -1;
    if (a->hi > b->hi) return a->sign ? -1 : 1;
    if (a->hi == b->hi && a->lo > b->lo) return a->sign ? -1 : 1;
    if (b->hi > a->hi) return a->sign ? 1 : -1;
    if (b->hi == a->hi && b->lo > a->lo) return a->sign ? 1 : -1;
    return 0;
}
