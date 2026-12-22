#include "common.h"

struct G2B34 {
    u8 f0[0xC]; u32 fC; u8 f10; u8 f11; u8 f12[8]; u8 f1A; u8 f1B; u8 f1C[4]; u8 f20; u8 f21; u8 f22; u8 f23[2]; u8 f25; u8 f26;
    u8 f27[0x105]; u8 f12C; u8 f12D[0x3F]; u32 f16C; u8 f170[0x30]; void *f1A0; void *f1A4;
};
extern struct G2B34 *D_03000A18;
extern u32 D_030009E0[];
extern u32 D_0300438C;
extern u32 D_03005EBC;
extern u8 D_03005F8C, D_03005F94;
extern u16 D_03006554;
extern u8 D_08068540[], D_080311B8[], D_08031458[], D_08031460[];
extern void sub_080008B0(void), sub_08000C78(void), sub_08000D54(void);
extern void sub_0800AA60(void *), sub_080004CC(u8), sub_08017934(void), sub_08019368(void), sub_080016E0(void);
extern void sub_08000DFC(u32, void *);
extern void sub_08001C84(void), sub_08001DF0(void), sub_08001804(void), sub_0800148C(void), sub_0800136C(void), sub_08015B2C(void), sub_08017318(void), sub_08002164(void), sub_080029BC(void);
#define REG16(a) (*(volatile u16 *)(a))
static inline void IrqSetup(void)
{
    REG16(0x04000208) = 0;
    D_030009E0[2] = (u32)sub_080008B0;
    D_030009E0[4] = (u32)sub_08000D54;
    D_030009E0[3] = (u32)sub_08000C78;
    D_030009E0[5] = (u32)sub_08000D54;
    D_030009E0[6] = (u32)sub_08000D54;
    D_030009E0[7] = (u32)sub_08000D54;
    D_030009E0[1] = (u32)&D_0300438C;
    D_030009E0[0] = (u32)&D_0300438C;
    D_030009E0[8] = (u32)sub_08000D54;
    D_030009E0[9] = (u32)sub_08000D54;
    D_030009E0[10] = (u32)sub_08000D54;
    D_030009E0[11] = (u32)sub_08000D54;
    D_030009E0[12] = (u32)sub_08000D54;
    D_030009E0[13] = (u32)sub_08000D54;
    REG16(0x04000200) = 5;
    REG16(0x04000004) = 0x28;
    REG16(0x04000208) = 1;
}
void sub_08002B34(void) {
    REG16(0x04000000) = 0x800;
    sub_0800AA60(D_08068540);
    REG16(0x04000000) = 0x800;
    D_03000A18->f11 = 1;
    D_03000A18->f1A = 7;
    D_03000A18->f1A0 = D_08031460;
    D_03000A18->f1A0 = D_03000A18->f1A4 = D_08031458;
    D_03000A18->f25 = 1;
    D_03000A18->f26 = 1;
    D_03000A18->f12C = 4;
    sub_080004CC(D_03000A18->f12C);
    D_03006554 = 0;
    IrqSetup();
    while (1) {
        D_03005EBC = 0x0203F000;
        sub_08017934();
        sub_08019368();
        sub_080016E0();
        D_03005F8C = D_03005F94 = D_03000A18->f20 = 1;
        D_03000A18->f1B = D_03000A18->f22 = 0;
        sub_08000DFC(D_03000A18->f16C, D_080311B8);
        REG16(0x04000000) = 0x800;
        D_03000A18->fC = 0;
        IrqSetup();
        switch (D_03000A18->f1A) {
        case 0: sub_08001C84(); break;
        case 1: sub_08001DF0(); break;
        case 2: sub_08001804(); break;
        case 3: sub_0800148C(); break;
        case 4: sub_0800136C(); break;
        case 5: sub_08015B2C(); sub_08017318(); break;
        case 6: sub_08002164(); break;
        case 7: sub_080029BC(); break;
        }
    }
}
