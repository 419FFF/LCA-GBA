#include "common.h"

typedef unsigned long long UD;
typedef struct {
    unsigned int class;
    unsigned int sign;
    int normal_exp;
    union { UD ll; } fraction;
} fpn;
extern void sub_080197D8(void *, fpn *);
extern double sub_08019690(fpn *);
extern UD sub_0801ADAC(UD, UD);
extern fpn D_03005DE0;

static inline int isnan_(fpn *x) { return x->class == 0 || x->class == 1; }
static inline int isinf_(fpn *x) { return x->class == 4; }
static inline int iszero_(fpn *x) { return x->class == 2; }

static inline fpn *fpmul(fpn *a, fpn *b, fpn *tmp)
{
    UD low = 0;
    UD high = 0;

    if (isnan_(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isnan_(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    if (isinf_(a)) {
        if (iszero_(b))
            return &D_03005DE0;
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isinf_(b)) {
        if (iszero_(a))
            return &D_03005DE0;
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
    {
        UD nl = a->fraction.ll & 0xffffffff;
        UD nh = a->fraction.ll >> 32;
        UD ml = b->fraction.ll & 0xffffffff;
        UD mh = b->fraction.ll >> 32;
        UD pp_ll = sub_0801ADAC(ml, nl);
        UD pp_hl = sub_0801ADAC(mh, nl);
        UD pp_lh = sub_0801ADAC(ml, nh);
        UD pp_hh = sub_0801ADAC(mh, nh);
        UD res2 = 0;
        UD res0 = 0;
        UD ps_hh = pp_hl + pp_lh;
        if (ps_hh < pp_hl)
            res2 += 0x100000000LL;
        pp_hl = (ps_hh << 32) & 0xffffffff00000000ULL;
        res0 = pp_ll + pp_hl;
        if (res0 < pp_ll)
            res2++;
        res2 += ((ps_hh >> 32) & 0xffffffffLL) + pp_hh;
        high = res2;
        low = res0;
    }

    tmp->normal_exp = a->normal_exp + b->normal_exp;
    tmp->sign = a->sign != b->sign;
    tmp->normal_exp += 4;
    while (high >= 0x2000000000000000ULL) {
        tmp->normal_exp++;
        if (high & 1) {
            low >>= 1;
            low |= 0x8000000000000000ULL;
        }
        high >>= 1;
    }
    while (high < 0x1000000000000000ULL) {
        tmp->normal_exp--;
        high <<= 1;
        if (low & 0x8000000000000000ULL)
            high |= 1;
        low <<= 1;
    }
    if ((high & 0xff) == 0x80) {
        if (high & 0x100)
            high += 0x80;
        else if (low)
            high += 0x80;
    }
    tmp->fraction.ll = high;
    tmp->class = 3;
    return tmp;
}

double sub_08019B84(double arg_a, double arg_b)
{
    fpn a;
    fpn b;
    fpn tmp;
    sub_080197D8(&arg_a, &a);
    sub_080197D8(&arg_b, &b);
    return sub_08019690(fpmul(&a, &b, &tmp));
}
