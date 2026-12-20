#include "common.h"

typedef struct { u8 pad[0x78]; u32 a78; u32 a7c; } S3;
typedef struct { u16 v; u16 p; } E;
typedef struct { u8 pad0[8]; u32 f8; u32 fC; u8 pad[0x34-0x10]; u16 f34; u8 pad2[0x15C-0x36]; u8 f15C; u8 pad3[0x1AC-0x15D]; u32 f1AC; u32 f1B0; } SA;
typedef struct { u32 f0; u8 pad[0x13D-4]; u8 f13D; } SB;
extern SA *D_03000A18;
extern SB *D_03000A1C;
extern S3 *D_030032B8;
extern E *D_030001C4;
extern u32 sub_08000410(u32, u32);
extern void sub_0800431C(SB *, u32, u32);
void sub_0800732C(u8 *p) {
    u8 v = D_03000A18->f15C;
    u32 x = 0;
    if (D_03000A18->f34 == 0) {
        switch (p[0]) {
        case 0: x = p[1]; break;
        case 1: x = (u16)D_030032B8->a78; break;
        case 2: x = (u16)D_030032B8->a7c; break;
        case 3: x = D_030001C4[p[1]].v; break;
        }
        D_03000A18->f1AC = sub_08000410(v, x);
        D_03000A18->f1B0 = (u32)D_030032B8;
        D_03000A18->fC |= 8;
        if ((D_03000A18->f8 & 0x100) == 0) {
            switch (D_03000A1C->f13D) {
            case 0: sub_0800431C(D_03000A1C, 1, 15); break;
            case 1: sub_0800431C(D_03000A1C, 0x14, 15); break;
            case 2: sub_0800431C(D_03000A1C, 0x51, 15); break;
            case 3: sub_0800431C(D_03000A1C, 0x6D, 15); break;
            case 4: sub_0800431C(D_03000A1C, 0x78, 15); break;
            }
        }
    }
}
