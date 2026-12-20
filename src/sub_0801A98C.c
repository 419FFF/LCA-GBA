#include "common.h"

typedef struct { u32 cls; s32 sign; s32 exp; u32 frac; } FP;
static inline int ISNAN(FP *x) { return x->cls <= 1; }
static inline int ISINF(FP *x) { return x->cls == 4; }
static inline int ISZERO(FP *x) { return x->cls == 2; }
s32 sub_0801A98C(FP *a, FP *b) {
    if (ISNAN(a) || ISNAN(b)) return 1;
    if (ISINF(a) && ISINF(b)) return b->sign - a->sign;
    if (ISINF(a)) return a->sign ? -1 : 1;
    if (ISINF(b)) return b->sign ? 1 : -1;
    if (ISZERO(a) && ISZERO(b)) return 0;
    if (ISZERO(a)) return b->sign ? 1 : -1;
    if (ISZERO(b)) return a->sign ? -1 : 1;
    if (a->sign != b->sign) return a->sign ? -1 : 1;
    if (a->exp > b->exp) return a->sign ? -1 : 1;
    if (a->exp < b->exp) return a->sign ? 1 : -1;
    if (a->frac > b->frac) return a->sign ? -1 : 1;
    if (a->frac < b->frac) return a->sign ? 1 : -1;
    return 0;
}
