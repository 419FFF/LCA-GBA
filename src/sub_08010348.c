#include "common.h"

typedef struct { void *a; u16 *b; } P;
typedef struct { u8 pad[0x50]; s32 unk50; u8 pad54[0x70 - 0x54]; s32 unk70; } O;
extern P D_0300406C;
extern u16 D_030009D0;
extern u16 D_03004020, D_03004022, D_03004024, D_03004026, D_03004028, D_0300402A;
extern void sub_0800431C(void *, u16, s32);
extern void sub_0801835C(s32, s32, s32);

void sub_08010348(O *o) {
    u16 *q;
    if (D_030009D0 & 1) {
        sub_0800431C(D_0300406C.a, D_0300406C.b[1], 0x19);
        q = &D_03004020;
    } else if (D_030009D0 & 2) {
        sub_0800431C(D_0300406C.a, D_0300406C.b[2], 0x19);
        q = &D_03004022;
    } else if (D_030009D0 & 0x40) {
        sub_0800431C(D_0300406C.a, D_0300406C.b[3], 0x19);
        q = &D_03004024;
    } else if (D_030009D0 & 0x80) {
        sub_0800431C(D_0300406C.a, D_0300406C.b[4], 0x19);
        q = &D_03004026;
    } else if (D_030009D0 & 0x20) {
        sub_0800431C(D_0300406C.a, D_0300406C.b[5], 0x19);
        q = &D_03004028;
    } else {
        goto l10;
    }
    if (o->unk50 == *q) goto ok;
    o->unk70 = 0x10;
    return;
l10:
    if (D_030009D0 & 0x10) {
        sub_0800431C(D_0300406C.a, D_0300406C.b[6], 0x19);
        if (o->unk50 == D_0300402A) {
ok:
            sub_0801835C(0x38, 0x3F, 0);
            o->unk70 = 8;
        } else {
            o->unk70 = 0x10;
        }
    }
}
