#include "common.h"

struct In { u32 cls; u32 sign; s32 exp; u32 frac; };
typedef union { struct { u32 frac:23; u32 exp:8; u32 sign:1; } f; u32 i; } FU;
static inline int IsNan(struct In *a) { return a->cls <= 1; }
static inline int IsInf(u32 c) { return c == 4; }
static inline int IsZero(u32 c) { return c == 2; }
u32 sub_0801A42C(struct In *a) {
    FU r;
    u32 frac = a->frac;
    u32 sign = a->sign;
    int exp = 0;
    s32 e;
    if (IsNan(a)) {
        exp = 0xFF;
        frac |= 0x100000;
    } else if (IsInf(a->cls)) {
        goto inf;
    } else if (IsZero(a->cls)) {
        frac = 0;
    } else if (frac != 0) {
        e = a->exp;
        if (e < -0x7E) {
            e = -0x7E - e;
            if (e > 0x19) frac = 0;
            else frac >>= e;
            frac >>= 7;
        } else if (e > 0x7F) {
inf:
            exp = 0xFF;
            frac = 0;
        } else {
            exp = e + 0x7F;
            if ((frac & 0x7F) == 0x40) {
                if (frac & 0x80) frac += 0x40;
            } else {
                frac += 0x3F;
            }
            if ((s32)frac < 0) {
                frac >>= 1;
                exp++;
            }
            frac >>= 7;
        }
    }
    r.f.frac = frac;
    r.f.exp = exp;
    r.f.sign = sign;
    return r.i;
}
