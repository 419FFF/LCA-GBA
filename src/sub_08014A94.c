#include "common.h"

struct G { u8 pad[0x13]; u8 f13; u8 f14; u8 pad2[0x21]; u16 f36; s32 f38; s32 f3c; u8 pad3[0x178]; s32 f1b8; u8 pad4[0x7C]; u8 f136x; };
struct H { u8 pad[0x13]; u8 f13; u8 f14; u8 p[0x21]; u16 f36; s32 f38; s32 f3c; };
extern struct G *D_03000A18;
extern u16 D_030032B6;
extern u16 D_030042DE;
extern s32 D_030042D4;
extern s32 D_030042D8;
extern u8 D_03006514;
extern u16 D_03006516;
extern void sub_0800AC2C(u8, void *);
void sub_08014A94(void) {
    D_03000A18->f3c = 0;
    D_03000A18->f38 = 0;
    D_03000A18->f1b8 = 0;
    D_03000A18->f13 = 15;
    D_030032B6 = 0;
    D_030042DE = 0;
    D_030042D4 = 0;
    D_030042D8 = 20;
    D_03000A18->f36 = 0;
    sub_0800AC2C(D_03000A18->f14, (u8 *)D_03000A18 + 310);
    D_03006514 = 1;
    D_03006516 = 0;
}
