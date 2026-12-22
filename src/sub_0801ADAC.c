#include "common.h"

struct DIstruct { s32 low, high; };
typedef union { struct DIstruct s; long long ll; } DIunion;
#define __BITS4 (32 / 4)
#define __ll_B (1L << (32 / 2))
#define __ll_lowpart(t) ((u32) (t) % __ll_B)
#define __ll_highpart(t) ((u32) (t) / __ll_B)
#define umul_ppmm(w1, w0, u, v) \
  do { \
    u32 __x0, __x1, __x2, __x3; \
    u32 __ul, __vl, __uh, __vh; \
    __ul = __ll_lowpart (u); \
    __uh = __ll_highpart (u); \
    __vl = __ll_lowpart (v); \
    __vh = __ll_highpart (v); \
    __x0 = (u32) __ul * __vl; \
    __x1 = (u32) __ul * __vh; \
    __x2 = (u32) __uh * __vl; \
    __x3 = (u32) __uh * __vh; \
    __x1 += __ll_highpart (__x0); \
    __x1 += __x2; \
    if (__x1 < __x2) __x3 += __ll_B; \
    (w1) = __x3 + __ll_highpart (__x1); \
    (w0) = __ll_lowpart (__x1) * __ll_B + __ll_lowpart (__x0); \
  } while (0)
#define __umulsidi3(u, v) ({DIunion __w; umul_ppmm (__w.s.high, __w.s.low, u, v); __w.ll; })
long long sub_0801ADAC(long long u, long long v)
{
    DIunion w;
    DIunion uu, vv;
    uu.ll = u, vv.ll = v;
    w.ll = __umulsidi3 (uu.s.low, vv.s.low);
    w.s.high += ((u32) uu.s.low * (u32) vv.s.high + (u32) uu.s.high * (u32) vv.s.low);
    return w.ll;
}
