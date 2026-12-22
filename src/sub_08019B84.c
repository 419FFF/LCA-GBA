#include "common.h"

typedef unsigned long long UDItype;
typedef enum { CLASS_SNAN, CLASS_QNAN, CLASS_ZERO, CLASS_NUMBER, CLASS_INFINITY } fp_class_type;
typedef struct {
    unsigned int class;
    unsigned int sign;
    int normal_exp;
    union { UDItype ll; } fraction;
} fp_number_type;
extern void sub_080197D8(void *, fp_number_type *);    /* unpack_d */
extern double sub_08019690(fp_number_type *);          /* pack_d */
extern UDItype sub_0801ADAC(UDItype, UDItype);         /* __muldi3 */
extern fp_number_type D_03005DE0;                      /* the default NaN */

static inline int isnan_(fp_number_type *x) { return x->class == CLASS_SNAN || x->class == CLASS_QNAN; }
static inline int isinf_(fp_number_type *x) { return x->class == CLASS_INFINITY; }
static inline int iszero_(fp_number_type *x) { return x->class == CLASS_ZERO; }

static inline fp_number_type *fpmul(fp_number_type *a, fp_number_type *b, fp_number_type *tmp)
{
    UDItype low = 0;
    UDItype high = 0;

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
        UDItype nl = a->fraction.ll & 0xffffffff;
        UDItype nh = a->fraction.ll >> 32;
        UDItype ml = b->fraction.ll & 0xffffffff;
        UDItype mh = b->fraction.ll >> 32;
        UDItype pp_ll = sub_0801ADAC(ml, nl);
        UDItype pp_hl = sub_0801ADAC(mh, nl);
        UDItype pp_lh = sub_0801ADAC(ml, nh);
        UDItype pp_hh = sub_0801ADAC(mh, nh);
        UDItype res2 = 0;
        UDItype res0 = 0;
        UDItype ps_hh = pp_hl + pp_lh;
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
    /* round to nearest even */
    if ((high & 0xff) == 0x80) {
        if (high & 0x100)
            high += 0x80;
        else if (low)
            high += 0x80;
    }
    tmp->fraction.ll = high;
    tmp->class = CLASS_NUMBER;
    return tmp;
}

/* libgcc's software double multiplication (__muldf3 from fp-bit.c). */
double sub_08019B84(double arg_a, double arg_b)
{
    fp_number_type a;
    fp_number_type b;
    fp_number_type tmp;
    sub_080197D8(&arg_a, &a);
    sub_080197D8(&arg_b, &b);
    return sub_08019690(fpmul(&a, &b, &tmp));
}
