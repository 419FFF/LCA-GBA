#include "common.h"

typedef struct {
    u8 pad0[0x14]; s32 x14; s32 x18; s32 x1C; s32 x20; s32 x24; s32 x28; s32 x2C; s32 x30;
    u8 pad34[0xCC]; u16 x100; u8 pad102[0x25]; u8 x127; u8 x128;
} Obj;
extern void sub_0800431C(Obj *, u32, u32);
extern void sub_08003474(Obj *);
extern f64 sub_0801A2A8(s32);
extern f64 sub_08019B1C(f64, f64);
extern s32 sub_0801A324(f64);
extern u8 D_03005EDD;

void sub_0800B440(Obj *p) {
    if (p->x127 != 0) {
        p->x20 = 0xBA;
        p->x24 = 0x14;
        p->x14 = p->x20 << 8;
        p->x18 = p->x24 << 8;
        p->x128 = 0x0D;
        p->x2C = 0x200;
        p->x30 -= 0x200;
        sub_0800431C(p, 0x1CB, 0x40);
    }
    p->x14 += p->x2C;
    p->x18 += p->x30;
    p->x20 = p->x14 >> 8;
    p->x24 = p->x18 >> 8;
    p->x30 = sub_0801A324(sub_08019B1C(sub_0801A2A8(p->x30), 51.2));
    if (p->x100++ > 0x77) {
        sub_08003474(p);
        D_03005EDD = 0;
    }
}
