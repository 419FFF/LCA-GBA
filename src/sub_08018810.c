#include "common.h"

typedef struct { u32 f0; s32 f4; u8 pad[0x24]; s32 f2C; } A;
typedef struct { u8 pad0[8]; u8 *f8; u32 fC; u32 f10; u32 f14; u8 pad18[4]; s32 f1C; s32 f20; u8 pad24[4]; s32 f28; s32 f2C; s32 f30; u8 pad34[0x14]; u32 *f48; u32 f4C; } B;
extern A D_030047DC;
extern B D_03005BC4;
extern u32 D_0300530C[];
extern s32 sub_08019358(s32, s32);
extern void sub_08018D28(s32);
void sub_08018804(s32 x) { sub_08018D28(x + 1); }
void sub_08018810(void) {
    u32 *p = D_0300530C;
    s32 n;
    s32 a = D_030047DC.f4;
    D_03005BC4.f1C = sub_08019358(a, sub_08019358(D_03005BC4.f28 * 2, 5));
    D_03005BC4.f20 = 0;
    n = D_030047DC.f2C;
    if (n != 0) {
        do {
            u32 v = *p;
            if (!(v & 1)) *p = v | 8;
            n--;
            p += 31;
        } while (n != 0);
    }
}
void sub_08018C7C(s32 a) {
    B *b = &D_03005BC4;
    u32 c;
    b->fC++;
    if (b->fC > b->f10) b->fC = b->f14;
    b->f30 = a;
    c = b->f8[b->fC];
    b->f2C = c;
    b->f4C = b->f48[c];
}
