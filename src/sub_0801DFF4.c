#include "common.h"

struct BigWord { u8 pad[16]; s32 count; u32 word[1]; };
extern s32 sub_080193AC(s32, s32);
extern struct BigWord *sub_0801DEEC(void *, s32);
extern struct BigWord *sub_0801DF5C(void *, struct BigWord *, s32, s32);

struct BigWord *sub_0801DFF4(void *a, const u8 *digits, s32 before, s32 total, u32 first)
{
    s32 t = sub_080193AC(total + 8, 9);
    s32 k = 0;
    s32 capacity = 1;
    s32 i;
    struct BigWord *b;
    while (t > capacity) {
        capacity <<= 1;
        ++k;
    }
    b = sub_0801DEEC(a, k);
    b->word[0] = first;
    b->count = 1;
    i = 9;
    if (before > 9) {
        digits += 9;
        do {
            s32 digit = *digits++ - '0';
            b = sub_0801DF5C(a, b, 10, digit);
        } while (++i < before);
        ++digits;
    } else {
        digits += 10;
    }
    if (i < total) {
        i = total - i;
        do {
            s32 digit = *digits++ - '0';
            b = sub_0801DF5C(a, b, 10, digit);
        } while (--i != 0);
    }
    return b;
}
