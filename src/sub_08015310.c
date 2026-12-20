#include "common.h"

extern volatile u8 D_03006523;
extern volatile u16 D_08033CF8[];
extern void sub_08003474(void *);
extern void sub_0800431C(void *, u16, u16);
void sub_08015310(u8 *p) {
    volatile u16 *table;
    u32 i;
    if (p[0x127]) {
        table = D_08033CF8;
        i = *(u32 *)(p + 0x70);
        sub_0800431C(p, table[i], 0);
    }
    if (D_03006523 == 1) sub_08003474(p);
}
