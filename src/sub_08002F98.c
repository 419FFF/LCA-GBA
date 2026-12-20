#include "common.h"

struct G { u8 pad[0x13]; u8 f13; u8 pad2[7]; u8 f1b; u8 pad3[0x18]; u16 f34; u8 pad4[0x128]; u8 f15e; };
extern struct G *D_03000A18;
extern u8 D_030009CC;
extern u8 D_030032AC;
extern u16 D_030032B6;
extern u8 D_03003FCC[];
extern s32 D_0300410C;
extern u8 D_03005F8C;
extern void sub_0800C16C(void);
extern void sub_0801AE94(void *, s32, s32);
void sub_08002F98(void) {
    sub_0801AE94(D_03003FCC, 0, 24);
    D_030009CC = 0;
    D_03000A18->f1b = 0;
    {
        u32 a = 0;
        u8 b = 0;
        struct G *g = D_03000A18;
        g->f34 = a;
        g->f13 = 15;
        D_030032B6 = a;
        sub_0800C16C();
        D_03000A18->f15e = b;
        D_030032AC = b;
        D_03005F8C = 1;
        D_0300410C = a;
    }
}
