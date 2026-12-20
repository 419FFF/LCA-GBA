#include "common.h"

extern u32 D_03005BC4;
extern struct { u8 pad[0x28]; u32 f28; u32 f2C; } D_030047DC;
extern u32 D_0300530C[][31];
extern u8 D_0300480C[], D_03004D8C[];
extern void sub_08019350(void *, void *, u32);

void sub_080179CC(void) {
    u32 z0, z1;
    u32 i;
    if ((D_03005BC4 & 3) == 1) {
        D_03005BC4 = (D_03005BC4 & ~1) | 2;
        for (i = 0; i < D_030047DC.f2C; i++)
            D_0300530C[i][0] |= 2;
        if (D_030047DC.f28 == 0) {
            z0 = 0;
            sub_08019350(&z0, D_0300480C, 0x01000160);
            z1 = 0;
            sub_08019350(&z1, D_03004D8C, 0x01000160);
        }
    }
}
