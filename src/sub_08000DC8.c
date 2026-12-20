#include "common.h"

extern u16 D_03006554;
extern u8 D_030009CC;
extern u8 D_0801EF58[];
u8 sub_08000DC8(void) {
    if (D_03006554 != 0) return 0x17;
    return D_0801EF58[D_030009CC++];
}
