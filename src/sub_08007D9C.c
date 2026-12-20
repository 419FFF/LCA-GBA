#include "common.h"

struct S { u8 pad[0xE4]; u8 a; };
extern struct S *D_030032B8;
extern u8 sub_08000DC8(void);
extern void sub_080116A4(void *, u8);
void sub_08007D9C(u8 *p) {
    u32 f = p[1] << 8;
    u32 r = sub_08000DC8() + 1;
    u32 v = r * f;
    sub_080116A4(&D_030032B8->a, (v >> 16) + p[0]);
}
