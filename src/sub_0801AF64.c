#include "common.h"

int sub_0801AF64(u8 *a, u8 *b) {
    u32 x;
    if ((((u32)a | (u32)b) & 3) == 0 && *(u32 *)a == *(u32 *)b) {
        do {
            x = *(u32 *)a;
            if ((x + 0xFEFEFEFF) & ~x & 0x80808080) return 0;
            a += 4; b += 4;
        } while (*(u32 *)a == *(u32 *)b);
    }
    while (*a && *a == *b) { a++; b++; }
    a = (u8 *)(u32)*a;
    b = (u8 *)(u32)*b;
    return (u32)a - (u32)b;
}
