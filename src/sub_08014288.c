#include "common.h"

struct G { u8 pad[0x1A]; u8 f1a; u8 pad1[0x1B]; u16 f36; u8 pad2[0xF4]; u8 f12c; u8 f12d; u8 pad3[1]; u8 f12f; u8 pad4[0x78]; void *f1a8; };
extern struct G *D_03000A18;
extern u8 D_030060B0[];
extern u8 sub_080148A4(void *, void **);
extern void sub_080004CC(u8);
void sub_08014288(void) {
    if (sub_080148A4(D_03000A18->f1a8, &D_03000A18->f1a8)) {
        D_03000A18->f1a = 0;
        if (D_03000A18->f12f != 0) {
            D_03000A18->f12d = D_03000A18->f12c;
            D_03000A18->f12c = 1;
            sub_080004CC(D_03000A18->f12c);
            D_03000A18->f1a8 = D_030060B0;
            D_03000A18->f36 = 0;
        }
    }
}
