#include "common.h"

typedef struct { u8 pad[4]; void *f4; } R;
typedef struct { u8 pad[0xC]; R *fC; } T;
extern u16 D_03005F90;
extern T *D_0300410C;
extern u8 D_030005CC[];
extern u8 D_08033CA0[], D_08033CA4[];
extern s32 sub_08000D58(s32);
extern void sub_0801AF24();
extern void sub_080006FC(void *, s32, s32, s32, s32);
void sub_08013DD8(void) {
    if (D_03005F90 == 0) {
        void *dst = D_0300410C->fC->f4;
        void *src = D_08033CA0;
        sub_0801AF24(dst, src, sub_08000D58(0x15));
    }
    sub_0801AF24(D_030005CC, D_08033CA4);
    sub_080006FC(D_030005CC, 0x19, 10, 14, 0);
}
