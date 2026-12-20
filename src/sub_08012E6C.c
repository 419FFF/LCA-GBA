#include "common.h"

struct O { u8 p0[4]; s32 p4; u8 p8[0x1c]; s32 p24; u8 pad[0xd8]; u16 ang; u8 pad2[0x25]; u8 f127; u8 state; };
extern u32 D_0300410C;
extern u8 D_03006074[];
extern u16 D_0801F058[];
extern u8 sub_08000DC8(void);
extern void sub_08003474(struct O *);
void sub_08012E6C(struct O *o) {
    if (D_0300410C == (u32)D_03006074) {
        if (o->f127 != 0) {
            o->state = 12;
            o->p4 = o->p24;
            o->ang = sub_08000DC8();
        }
        { const s16 *table = (const s16 *)D_0801F058;
        unsigned mask = 255;
        int wave = table[o->ang & mask];
        o->p24 = o->p4 - (wave >> 6);
        o->ang = (o->ang + 4) & mask;
        }
    } else {
        sub_08003474(o);
    }
}
