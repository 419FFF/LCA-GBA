#include "common.h"

typedef struct { u8 pad[0x112]; u16 f112; s16 f114; u8 p2[0x128-0x116]; u8 f128; } O;
extern u32 D_030009D8;
extern s32 D_030032B8;
void sub_0800492C(s32, s32);
void sub_08005DF4(O *o) {
    if (D_030009D8 & 1) {
        if (o->f114 != 0) {
            if (o->f128 != 0xE)
                o->f128 = 0xE;
            else
                o->f128 = o->f112;
            o->f114--;
        } else {
            o->f128 = o->f112;
            sub_0800492C(D_030032B8, 0);
        }
    }
}
