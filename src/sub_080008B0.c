#include "common.h"

struct G { u8 p0[0xC]; u32 flags; u8 p1[3]; u8 c13; u8 p2[0x10A]; s32 c120; };
extern struct G *D_03000A18;
extern u16 D_03006554;
extern s32 D_030009D8;
extern void *D_030009DC;
extern u8 D_030009CC;
extern s32 D_030045DC[];
extern u16 D_03007FF8;
extern void sub_080011F4(void);
extern void sub_08017A48(void);
extern void sub_08018084(void);
extern void sub_08019370(void *);

void sub_080008B0(void) {
    sub_08018084();
    if (!(D_03000A18->flags & 0x400)) {
        sub_080011F4();
        if (D_03006554 == 0 && !(D_030009D8 & 1) && D_03000A18->c13 != 0)
            D_03000A18->c13--;
        if (D_030009DC != NULL)
            sub_08019370(D_030009DC);
    }
    sub_08017A48();
    if (D_03006554 == 0) {
        D_030009D8++;
        D_030009CC++;
        D_03000A18->c120++;
    } else {
        D_030045DC[1]++;
    }
    D_03007FF8 = 1;
}
