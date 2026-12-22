#include "common.h"

struct E { s32 f0; u8 pad[0x78]; };
struct T { u8 pad[8]; u32 f8; u8 pad2[0x1C]; u32 f28; u32 f2c; };
extern struct E D_0300530C[];
extern struct T D_030047DC;
extern void sub_0801804C(void);
void sub_08017F64(u32 n) {
    u32 i;
    if (n > 0x12) {
        n = 0x12;
    } else if (n < D_030047DC.f28) {
        for (i = D_030047DC.f2c + n; i < D_030047DC.f8; i++)
            D_0300530C[i].f0 = 1;
    }
    if (n > 0x12 - D_030047DC.f2c)
        n = 0x12 - D_030047DC.f2c;
    D_030047DC.f28 = n;
    D_030047DC.f8 = D_030047DC.f2c + n;
    if (D_030047DC.f8 == 0)
        sub_0801804C();
}
