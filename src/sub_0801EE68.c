#include "common.h"

extern s32 D_030001C0;
s32 sub_0801EAFC(s32, s32, s32);
s32 sub_0801EE68(s32 *a, s32 b, s32 c, s32 d) {
    s32 r;
    D_030001C0 = 0;
    r = sub_0801EAFC(b, c, d);
    if (r == -1) {
        s32 t = D_030001C0;
        if (t != 0) *a = t;
    }
    return r;
}
