#include "common.h"

typedef struct { s32 pad; s32 f4; } G;
typedef struct {
    u8 p0[0x20]; s32 x, y; u8 p1[0x68-0x28]; s32 flags; u8 p2[4]; s32 f70;
    u8 p3[0x100-0x74]; u16 f100; u8 p4[0x112-0x102]; s16 f112;
    u8 p5[0x127-0x114]; u8 f127; u8 f128; u8 p6[0x133-0x129]; u8 f133;
} O;
extern G *D_030001C8;
extern u8 D_03003E45;
extern s16 D_0801F058[];
s32 sub_08019558(s32, s32);
s32 sub_080195D0(s32, s32);
void sub_0800431C(void *, s32, s32);

void sub_0800B4E8(O *o) {
    s32 r = sub_080195D0(sub_080195D0(sub_08019558(D_030001C8->f4, 0x3C), 0x3C), 10);
    if (o->f127 != 0) {
        o->f128 = 0xD;
        o->x = 0xBA;
        o->y = 0x14;
        o->f133 = 1;
        o->flags |= 0x300;
    }
    if (D_03003E45 != r) {
        o->f70 = 1;
    }
    if (o->f70 != 0) {
        o->f112 = 0x100 - D_0801F058[(u8)o->f100] / 2;
        o->f100 += 12;
        if (o->f100 > 0x7F) {
            o->f70 = 0;
            o->f100 = 0;
        }
    } else {
        o->f112 = 0x100;
    }
    sub_0800431C(o, r + 0x1CC, 0);
}
