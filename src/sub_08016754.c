#include "common.h"

typedef struct S { u8 p[0x16]; u16 f16; u16 f18; } S;
typedef struct R { u8 p[4]; u16 f4; } R;
extern u16 D_03006552;
extern u32 D_030045D0;
extern S D_030045DC;
extern u16 D_030045D4, D_030045D6, D_030045D8, D_030045CC;
extern R D_03004690;
extern u32 D_04000128;
extern u16 D_04000004;
extern s32 D_0203FFFC;
void sub_080166EC(void);
void sub_080168D0(s32);

s32 sub_08016754(u16 a) {
    u32 t;
    D_03006552 = a;
    sub_080168D0(0);
    t = D_030045D0 & 0xF;
    if (t == 3) {
        D_030045DC.f16 = 2;
        D_030045D4 = t;
    } else {
        D_030045DC.f16 = 0;
        D_030045D4 = 0;
    }
    if (D_030045DC.f16 != 0) {
        if ((D_030045D0 & D_030045D4) == D_030045D4) {
            D_030045DC.f18 = (D_04000128 << 26) >> 30;
            D_030045D8 = 1;
        }
        if (D_030045DC.f16 != 0) {
            if ((D_030045D0 & D_030045D4) == D_030045D4 && D_030045D8 != 0 && D_03004690.f4 == 0x3923 && D_030045DC.f18 < D_030045DC.f16) {
                D_030045CC = 0;
                return 0;
            }
        }
    }
    if (D_030045D0 & 0x80) {
        if (D_030045D6 == 0) {
            D_04000004 = 0x28;
            D_0203FFFC = 1;
            sub_080166EC();
            D_030045D6 = 1;
        }
        return 4;
    }
    if (D_030045D8 != 0)
        return 5;
    return 3;
}
