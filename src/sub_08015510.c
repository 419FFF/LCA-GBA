#include "common.h"

struct S { u8 pad[0x12]; u8 f12; };
extern struct S *D_03000A18;
extern u8 D_0300652C;
extern u32 D_03004314[];
extern void sub_08003474(u32);
extern void sub_080153BC(s32);

#define CLEAR() do { \
    if (D_0300652C != 0) { \
        u16 i; \
        for (i = 0; i < 8; i++) sub_08003474(D_03004314[i]); \
    } \
    D_0300652C = 0; } while (0)

void sub_08015510(void) {
    switch (D_03000A18->f12) {
    case 0:
        CLEAR();
        break;
    case 1:
        CLEAR();
        sub_080153BC(0x1E1);
        break;
    case 2:
        CLEAR();
        sub_080153BC(0x1E2);
        break;
    case 3:
        CLEAR();
        sub_080153BC(0x1E3);
        break;
    }
}
