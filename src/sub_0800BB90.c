#include "common.h"

struct E { u8 p0[0x50]; u32 k; u8 p1[0x1C]; s32 n; u8 p2[0x8C]; u16 a; u16 b; u8 p3[0x28]; u8 c; };
extern struct E *D_03003E28[];
extern u8 D_03005EDC;
extern void sub_0800431C(struct E *, int, int);
extern int sub_08019488(u16, u8);
void sub_0800BB90(u8 f) {
    u32 k = D_03003E28[0]->k;
    u16 i;
    if (f) {
        D_03005EDC = 7;
        for (i = 0; i <= 6; i++) {
            struct E *e = D_03003E28[i];
            switch (k) {
            case 0: sub_0800431C(e, 0xBB, 0x1E); e->b = sub_08019488(e->a, e->c) << 8; break;
            case 1: sub_0800431C(e, 0xBD, 0x1E); e->b = sub_08019488(e->a, e->c) << 8; break;
            case 2: sub_0800431C(e, 0xBE, 0x1E); e->b = sub_08019488(e->a, e->c) << 8; break;
            default: continue;
            }

        }
    } else {
        D_03005EDC = 2;
        for (i = 0; i <= 6; i++) {
            struct E *e = D_03003E28[i];
            if (e->n >= D_03005EDC)
                sub_0800431C(e, 0xBF, 0x1E);
        }
    }
}
