#include "common.h"

typedef struct { u32 f0; u32 pad4; u32 f8; u8 pad[0x1C]; u32 f28; u32 f2C; } G;
typedef struct { u8 pad[0x38]; s32 f38; s32 f3C; u32 *f40; } B;
extern G D_030047DC;
extern B D_03005BC4;
extern u32 D_0300530C[];
extern u32 D_03005D84;
extern void sub_0801804C(void);
extern void sub_080176F0(void);
void sub_08018188(s32 x) {
    u32 *p = D_0300530C;
    s32 n;
    D_03005BC4.f38 = 0;
    D_03005BC4.f3C = x;
    n = D_030047DC.f2C;
    if (n != 0) {
        do {
            u32 v = *p;
            if (!(v & 1)) *p = v | 0x10;
            n--;
            p += 31;
        } while (n != 0);
    }
}
u32 sub_080181FC(s32 i) {
    u32 *t = D_03005BC4.f40;
    if (t == 0) return D_030047DC.f2C;
    return *((u8 *)t + t[i + 1]);
}
void sub_08018274(u32 a, u32 b) {
    u32 x, n, t;
    D_030047DC.f28 = a;
    D_03005D84 = b;
    x = a;
    if (x > 0x12) x = 0x12;
    n = D_030047DC.f2C;
    t = 0x12 - n;
    if (x > t) x = t;
    D_030047DC.f28 = x;
    D_030047DC.f8 = n + x;
    if (D_030047DC.f8 == 0) sub_0801804C();
    if (a != 0 && !(D_030047DC.f0 & 1)) sub_080176F0();
}
