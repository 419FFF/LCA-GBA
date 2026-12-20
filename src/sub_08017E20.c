#include "common.h"

extern void sub_08018800(void);
extern void sub_08018544(void);
extern u32 D_030047DC[];
extern u32 D_03005DD8;
extern u32 D_03005DDC;
struct Dma { volatile u32 src, dst, cnt; };
void sub_08017E20(u32 a, u32 b)
{
    struct Dma *d = (struct Dma *)0x040000D4;
    u32 zero;
    d->src = (u32)sub_08018800;
    d->dst = 0x03000000;
    d->cnt = 0x84000038;
    d->cnt;
    zero = 0;
    d->src = (u32)&zero;
    d->dst = (u32)D_030047DC;
    d->cnt = 0x8500000C;
    d->cnt;
    zero = 0;
    d->src = (u32)&zero;
    d->dst = 0x03005BC4;
    d->cnt = 0x85000070;
    d->cnt;
    zero = 0;
    d->src = (u32)&zero;
    d->dst = 0x03005D84;
    d->cnt = 0x85000002;
    d->cnt;
    D_030047DC[9] = (u32)sub_08018544;
    D_03005DD8 = a;
    D_03005DDC = b;
}
