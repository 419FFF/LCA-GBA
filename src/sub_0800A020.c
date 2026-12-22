#include "common.h"

struct EntA020 { s32 a; s32 b; u8 rest[0x2C]; };
struct GsA020 {
    u8 pad0[0x19]; u8 f19; u8 f1A; u8 f1B; u8 pad1[0x1C]; s32 x; s32 y; u8 pad2[0x48];
    struct EntA020 e[4]; u8 pad3[6]; u8 f15E;
};
struct MapA020 { u8 pad[0x10]; s32 w; s32 h; };
extern struct GsA020 *D_03000A18;
extern struct MapA020 *D_03003D3C;
extern u16 *D_03003D54;
extern u16 *D_03003D58;
extern u32 D_03003DE8[];
extern u32 D_03003D44;
extern u32 D_03003D48;
extern void sub_08009F10(void);
extern void sub_08011710(void *, u32, s32, s32, s32, u32, u8);
extern void sub_08019350(const void *, void *, u32);
#define DmaFill(tmp, dest) { tmp = 0; { vu32 *dma = (vu32 *)0x040000D4; dma[0] = (u32)&tmp; dma[1] = (u32)(dest); dma[2] = 0x85000100; dma[2]; } }
static inline void CpuFill2(vu32 *tmp, void *dest) { *tmp = 0; sub_08019350((void *)tmp, dest, 0x01000100); }
static inline void CpuSet2(vu32 *tmp, void *dest) { sub_08019350((void *)tmp, dest, 0x01000100); }
void sub_0800A020(void)
{
    if (D_03000A18->x < 0)
        D_03000A18->x = 0;
    if (D_03000A18->y < 0)
        D_03000A18->y = 0;
    if (D_03000A18->x > (D_03003D3C->w - 0x20) * 8)
        D_03000A18->x = (D_03003D3C->w - 0x20) * 8;
    if (D_03000A18->y > (D_03003D3C->h - 0x14) * 8)
        D_03000A18->y = (D_03003D3C->h - 0x14) * 8;
    if (D_03000A18->f1B == 0 && D_03000A18->f15E == 0 && D_03000A18->f1A != 3)
        sub_08009F10();
    if (D_03000A18->f15E <= 3) {
        u16 off = D_03000A18->f15E << 9;
        u16 *p5 = D_03003D54 + off;
        u16 *p6 = D_03003D58 + off;
        vu32 z1;
        vu32 z2;
        if (D_03000A18->f1A == 5) {
            CpuFill2(&z1, p5);
            z2 = 0;
            CpuSet2(&z2, p6);
        } else {
            DmaFill(z2, p5);
            DmaFill(z2, p6);
        }
        sub_08011710(D_03003D54, D_03003DE8[0], D_03000A18->e[D_03000A18->f19].a * 2, D_03000A18->e[D_03000A18->f19].b * 2, 0x40, D_03003D44, D_03000A18->f15E);
        sub_08011710(D_03003D58, D_03003DE8[1], D_03000A18->e[D_03000A18->f19].a * 2, D_03000A18->e[D_03000A18->f19].b * 2, 0x40, D_03003D48, D_03000A18->f15E);
        D_03000A18->f15E++;
    }
}
