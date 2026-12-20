#include "common.h"

extern volatile u32 D_030045DC[];
extern volatile u16 D_03006554;
extern void sub_08016704(void);
void sub_08017318(void) {
    if (D_03006554) {
        D_030045DC[3] = 0;
        sub_08016704();
        D_03006554 = 0;
    }
}
