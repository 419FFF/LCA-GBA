#include "common.h"

struct E { s32 f0; u8 pad[0x78]; };
struct T { u8 pad[0x20]; s32 f20; };
struct U { u8 pad[4]; s32 f4; };
struct V { u8 pad[0x3C]; s32 f3c; };
extern struct E D_0300530C[18];
extern struct T D_030047DC;
extern struct V D_03005BC4;
extern struct U D_03005D84;
extern void sub_08017388(s32);
extern void sub_08017508(s32);
extern void sub_08017FE0(s32);
extern void sub_0801804C(void);
void sub_08017EFC(s32 a, s32 b, s32 c) {
    u32 i;
    sub_0801804C();
    for (i = 0; i < 18; i++) D_0300530C[i].f0 = 1;
    *(u16 *)0x04000088 = 0x200;
    D_030047DC.f20 = c;
    sub_08017508(a);
    sub_08017FE0(b);
    sub_08017388(4);
    sub_08017388(0);
    D_03005BC4.f3c = D_03005D84.f4 = 0x100;
}
