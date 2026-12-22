#include "common.h"

enum FpClass { CLASS_SNAN, CLASS_QNAN, CLASS_ZERO, CLASS_NUMBER, CLASS_INFINITY };
struct FpNumber { u32 cls; u32 sign; s32 exp; u32 frac; };
typedef union { struct { u32 frac:23; u32 exp:8; u32 sign:1; } f; u32 raw; } FloatBits;
static inline int IsNan(struct FpNumber *num) { return num->cls <= CLASS_QNAN; }
static inline int IsInf(u32 cls) { return cls == CLASS_INFINITY; }
static inline int IsZero(u32 cls) { return cls == CLASS_ZERO; }

// libgcc soft-float __pack_f: packs an unpacked number (with 7 guard bits) into IEEE single format.
u32 sub_0801A42C(struct FpNumber *src) {
    FloatBits result;
    u32 frac = src->frac;
    u32 sign = src->sign;
    int exp = 0;
    s32 e;
    if (IsNan(src)) {
        exp = 0xFF;
        frac |= 0x100000;
    } else if (IsInf(src->cls)) {
        goto inf;
    } else if (IsZero(src->cls)) {
        frac = 0;
    } else if (frac != 0) {
        e = src->exp;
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
    result.f.frac = frac;
    result.f.exp = exp;
    result.f.sign = sign;
    return result.raw;
}
