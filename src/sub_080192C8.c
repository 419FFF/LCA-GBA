#include "common.h"

extern const s16 D_08033DCC[];
void sub_080192C8(s32 *s) {
    s[21] += s[19];
    s[14] += (s[20] * D_08033DCC[s[21] & 63]) >> 5;
    if (s[14] > 64)
        s[14] = 64;
    else if (s[14] < 0)
        s[14] = 0;
}
