#include "common.h"

typedef struct { u8 f0; u8 pad[7]; u8 f8; } S44;
typedef struct { u8 pad[0x14]; u16 f14; u16 pad16; u16 f18; u8 pad1A[4]; u16 f1E; u16 pad20; u16 f22; } S45;
extern S44 D_030044CC;
extern S45 D_030045DC;
extern void sub_08016704(void);
extern void sub_0801637C(void);
void sub_080166EC(void) { if (D_030044CC.f0) D_030044CC.f8 = 1; }
s32 sub_0801736C(void) {
    s32 r;
    if (D_030045DC.f22 > 0x78) { r = 1; D_030045DC.f14 = r; }
    else r = 0;
    return r;
}
void sub_0801733C(void) {
    sub_08016704();
    sub_0801637C();
    if (D_030045DC.f18 == 0) D_030044CC.f0 = 8;
    sub_080166EC();
    D_030045DC.f1E = 1;
}
