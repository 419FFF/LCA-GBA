#include "common.h"

extern void sub_080197D8(void *, void *);
extern void *sub_080198B0(void *, void *, void *);
extern void sub_08019690(void *);
void sub_08019B4C(u32 a, u32 b, u32 c, u32 d) {
    u8 frame[0x4C];
    u32 *p;
    *(u32 *)(frame + 0x3C) = a;
    *(u32 *)(frame + 0x40) = b;
    *(u32 *)(frame + 0x44) = c;
    *(u32 *)(frame + 0x48) = d;
    sub_080197D8(frame + 0x3C, frame);
    sub_080197D8(frame + 0x44, p = (u32 *)(frame + 0x14));
    p[1] ^= 1;
    sub_08019690(sub_080198B0(frame, p, frame + 0x28));
}
