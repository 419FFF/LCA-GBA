#include "common.h"

struct P { u8 pad[0x64]; u32 f64; };
struct G { u8 pad[0x90]; struct P *f90; u8 pad2[0x6E]; u16 f102; u8 pad3[0x35]; u8 f139; u8 pad4[2]; u8 f13c; };
extern struct G *D_030032B8;
extern void sub_0800431C(struct G *, u32, u8);
extern u8 sub_08009200(struct G *);
void sub_08007BF0(u8 *a) {
    D_030032B8->f102 = 0;
    D_030032B8->f13c = 0xFF;
    sub_0800431C(D_030032B8, (a[2] << 8) | a[0], a[1]);
    if (sub_08009200(D_030032B8)) {
        if (!(D_030032B8->f90->f64 & 0x08000000))
            D_030032B8->f139 = 1;
        D_030032B8->f90 = 0;
    }
}
