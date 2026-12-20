#include "common.h"

typedef struct { u32 low; u32 high; } DI;
typedef union { DI s; u64 ll; } DIu;
u64 sub_0801AD78(u64 u, s32 b) {
    DIu w;
    DIu uu;
    s32 bm;
    if (b == 0) return u;
    uu.ll = u;
    bm = 32 - b;
    if (bm <= 0) {
        w.s.high = 0;
        w.s.low = uu.s.high >> -bm;
    } else {
        u32 carries = uu.s.high << bm;
        w.s.high = uu.s.high >> b;
        w.s.low = ((u32)uu.s.low >> b) | carries;
    }
    return w.ll;
}
