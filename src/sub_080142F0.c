#include "common.h"

typedef struct { u8 p[0x12F]; u8 f; u8 q[0x1A8-0x130]; s32 r; } G;
extern G *D_03000A18;
extern u8 D_030042C0;
extern s32 D_030042C4, D_030042C8;
extern s16 D_030032B6;
extern u8 D_08033CD8[], D_08033CE0[];
extern u32 sub_0800AC94(void *);
extern s32 sub_08014074(u32, s32);
void sub_080142F0(void)
{
    s32 k = 0;
    u8 r;
    if (D_03000A18->f != 0) {
        r = sub_0800AC94(D_08033CD8);
        k = 1;
    } else {
        r = sub_0800AC94(D_08033CE0);
    }
    if (r != 0xFF)
        D_03000A18->r = sub_08014074(r, k);
    else
        D_03000A18->r = 0;
    D_030042C0 = 1;
    D_030042C4 = 600;
    D_030042C8 = 20;
    D_030032B6 = 0;
}
