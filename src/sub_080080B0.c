#include "common.h"

struct S { u8 pad[0x78]; u32 arr[0x1B]; u8 b; };
extern struct S *D_030032B8;
extern u32 *D_030001C4;
extern void sub_080116A4(void *, u8);
void sub_080080B0(u8 *p) {
    struct S *s = D_030032B8;
    u32 offset = p[0] * 4;
    u8 *base = (u8 *)s + 0x78;
    u32 *q = (u32 *)(base + offset);
    if (*q == D_030001C4[p[1]]) {
        sub_080116A4((u8 *)s + 0xE4, p[2]);
    }
}
