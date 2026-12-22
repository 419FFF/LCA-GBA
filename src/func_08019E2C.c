#include "common.h"

typedef unsigned long long u64x;
typedef struct {
    int class;
    unsigned int sign;
    int normal_exp;
    u64x fraction;
} __attribute__((packed, aligned(4))) fpn;

extern fpn D_03005DE0;
extern void sub_080197D8(double *, fpn *);
extern double sub_08019690(fpn *);

static inline int isnan_(fpn *x) { return x->class == 0 || x->class == 1; }
static inline int isinf_(fpn *x) { return x->class == 4; }
static inline int iszero_(fpn *x) { return x->class == 2; }

static inline fpn *fpdiv_parts(fpn *a, fpn *b)
{
    u64x bit;
    u64x numerator;
    u64x denominator;
    u64x quotient;

    if (isnan_(a))
        return a;
    if (isnan_(b))
        return b;

    a->sign = a->sign ^ b->sign;

    if (isinf_(a) || iszero_(a)) {
        if (a->class == b->class)
            return &D_03005DE0;
        return a;
    }
    if (isinf_(b)) {
        a->fraction = 0;
        a->normal_exp = 0;
        return a;
    }
    if (iszero_(b)) {
        a->class = 4;
        return a;
    }

    a->normal_exp = a->normal_exp - b->normal_exp;
    numerator = a->fraction;
    denominator = b->fraction;

    if (numerator < denominator) {
        numerator *= 2;
        a->normal_exp--;
    }
    bit = 0x1000000000000000ULL;
    quotient = 0;
    while (bit) {
        if (numerator >= denominator) {
            quotient |= bit;
            numerator -= denominator;
        }
        bit >>= 1;
        numerator *= 2;
    }

    if ((quotient & 0xff) == 0x80) {
        if (quotient & 0x100)
            quotient += 0x80;
        else if (numerator)
            quotient += 0x80;
    }

    a->fraction = quotient;
    return a;
}

double func_08019E2C(double arg_a, double arg_b)
{
    fpn a;
    fpn b;
    fpn *res;

    sub_080197D8(&arg_a, &a);
    sub_080197D8(&arg_b, &b);
    res = fpdiv_parts(&a, &b);
    return sub_08019690(res);
}
