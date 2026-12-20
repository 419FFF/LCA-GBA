#include "common.h"

u8 *sub_0801DDDC(u8 *s, s32 c, u32 n) {
    u8 *q = s;
    u32 ch;
    u32 mask;
    u32 i, j, remaining;
    u8 *p;
    ch = c & 0xFF;
    if (n > 3 && ((u32)q & 3) == 0) {
        p = q;
        mask = 0;
        i = 0;
        do {
            mask = (mask << 8) + ch;
            i++;
        } while (i < 4);
        remaining = n;
        while (remaining > 3) {
            u32 w = *(u32 *)p ^ mask;
            if (((w + 0xFEFEFEFF) & ~w & 0x80808080) != 0) {
                q = p;
                j = 0;
                do {
                    if (*q == ch) return q;
                    q++;
                    j++;
                } while (j < 4);
            }
            remaining -= 4;
            p += 4;
        }
        q = p;
        n = remaining;
    }
    goto test;
scan:
    if (*q == ch) return q;
    q++;
test:
    { u32 old = n; n--; if (old) goto scan; }
    return 0;
}
