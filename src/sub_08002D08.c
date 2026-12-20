#include "common.h"

typedef struct { u8 b[0x34]; } E;
typedef struct {
    u8 pad0[0xC]; u32 unkC;
    u8 pad10[6]; u8 unk16; u8 pad17; u8 unk18;
    u8 pad19[0xA]; u8 unk23;
    u8 pad24[0x74 - 0x24];
    E e[1];
} G;
extern G *D_03000A18;

void sub_08002D08(void) {
    G *g = D_03000A18;
    if (g->unk23 != 0) {
        *(vu16 *)0x05000000 = 0;
        *(vu16 *)0x04000000 = 0x40;
        return;
    }
    if (g->unkC & 0x10) {
        *(vu16 *)0x04000000 = 0x1940;
        *(vu16 *)0x04000008 = (g->e[g->unk16].b[0] << 8) | 0x4007;
        *(vu16 *)0x0400000A = (g->e[g->unk16].b[1] << 8) | 0x400A;
        *(vu16 *)0x0400000E = (g->e[g->unk16].b[3] << 8) | 8;
    } else {
        *(vu16 *)0x04000000 = 0x1B40;
        *(vu16 *)0x04000008 = (g->e[g->unk18].b[0] << 8) | 0x4007;
        *(vu16 *)0x0400000A = (g->e[g->unk18].b[1] << 8) | 0x400E;
        *(vu16 *)0x0400000C = (g->e[g->unk16].b[2] << 8) | 5;
        *(vu16 *)0x0400000E = (g->e[g->unk16].b[3] << 8) | 4;
    }
}
