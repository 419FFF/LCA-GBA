#include "common.h"

u8 *sub_0801DE5C(u8 *dst, const u8 *src, u32 size)
{
    u8 *start = dst;
    u8 *out = dst;
    const u8 *in = src;
    u32 count;

    if (in < start && start < in + size) {
        in += size;
        out = start + size;
        count = size - 1;
        if (count != 0xFFFFFFFF) {
            do {
                *--out = *--in;
                count--;
            } while (count != 0xFFFFFFFF);
        }
    } else {
        if (size > 15 && (((u32)in | (u32)out) & 3) == 0) {
            u32 *d = (u32 *)out;
            const u32 *s = (const u32 *)in;
            while (size > 15) {
                *d++ = *s++; *d++ = *s++; *d++ = *s++; *d++ = *s++;
                size -= 16;
            }
            while (size > 3) { *d++ = *s++; size -= 4; }
            out = (u8 *)d;
            in = (const u8 *)s;
        }
        count = size - 1;
        if (count != 0xFFFFFFFF) {
            do { *out++ = *in++; count--; } while (count != 0xFFFFFFFF);
        }
    }
    return start;
}
