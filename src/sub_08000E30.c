#include "common.h"

/* identical to sub_08000CCC (matched), with its names changed by decompdecomp */
extern u32 D_03005EBC, D_03000A30;
extern u8 D_02040000[];
u32 sub_08000E30(u32 n) {
    u32 size = n;
    u32 old, rem, end, t;
    old = D_03005EBC;
    rem = size & 3;
    if (rem) { t = size + 4; size = t - rem; }
    end = old + size;
    D_03005EBC = end;
    D_03000A30 += size;
    if (end >= (u32)D_02040000) return 0;
    return old;
}
