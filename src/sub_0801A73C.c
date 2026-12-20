#include "common.h"

typedef struct { u32 cls; u32 sign; s32 exp; u32 mant; } FP;
extern void sub_0801A4E4(u32 *, FP *);
extern u32 sub_0801A42C(FP *);
extern u64 sub_0801ADAC(u64, u64);
extern FP D_03005DF8;

static inline int isnan_(FP *p) { return p->cls <= 1; }
static inline int isinf_(FP *p) { return p->cls == 4; }
static inline int iszero_(FP *p) { return p->cls == 2; }

static inline FP *mulparts(FP *a, FP *b, FP *tmp) {
    u32 lo, hi;
    s32 e;
    u64 p;
    if (isnan_(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isnan_(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    if (isinf_(a)) {
        if (iszero_(b)) return &D_03005DF8;
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isinf_(b)) {
        if (iszero_(a)) return &D_03005DF8;
        b->sign = a->sign != b->sign;
        return b;
    }
    if (iszero_(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (iszero_(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    p = sub_0801ADAC(a->mant, b->mant);
    hi = p >> 32;
    lo = p;
    tmp->exp = a->exp + b->exp;
    tmp->sign = a->sign != b->sign;
    e = tmp->exp + 2;
    tmp->exp = e;
    if ((s32)hi < 0) {
        do {
            e++;
            if (hi & 1) lo = (lo >> 1) | 0x80000000;
            hi >>= 1;
        } while ((s32)hi < 0);
        tmp->exp = e;
    }
    if (hi <= 0x3FFFFFFF) {
        u32 top = 0x80000000;
        u32 one = 1;
        u32 lim = 0x3FFFFFFF;
        s32 e2 = tmp->exp;
        do {
            e2--;
            hi <<= 1;
            if (lo & top) hi |= one;
            lo <<= 1;
        } while (hi <= lim);
        tmp->exp = e2;
    }
    if ((hi & 0x7F) == 0x40) {
        if ((hi & 0x80) || lo) hi += 0x40;
    }
    tmp->mant = hi;
    tmp->cls = 3;
    return tmp;
}

u32 sub_0801A73C(u32 x, u32 y) {
    FP a, b, tmp;
    sub_0801A4E4(&x, &a);
    sub_0801A4E4(&y, &b);
    return sub_0801A42C(mulparts(&a, &b, &tmp));
}
