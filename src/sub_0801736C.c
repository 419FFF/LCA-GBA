#include "common.h"

typedef struct { u8 pad[0x14]; u16 f14; u16 pad16; u16 f18; u8 pad1A[4]; u16 f1E; u16 pad20; u16 f22; } S45;
extern S45 D_030045DC;
s32 sub_0801736C(void) {
    if (D_030045DC.f22 > 0x78) { D_030045DC.f14 = 1; return 1; }
    return 0;
}
