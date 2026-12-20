#include "common.h"

struct O { u8 pad[0x70]; u32 f70; u8 pad2[0x112 - 0x74]; s16 f112; u8 pad3[0x127 - 0x114]; u8 f127; };
extern u8 *D_03000A18;
extern u8 D_030032AA;
extern s16 D_0801F058[];
extern void sub_0800431C(struct O *, s32, s32);

void sub_08002430(struct O *o) {
    s32 id;
    if (o->f127 != 0 && o->f70 <= 4) {
        switch (o->f70) {
        case 4: id = 0x26D; goto call;
        case 0: id = 0x26E; goto call;
        case 1: id = 0x26A; goto call;
        case 2: id = 0x26C;
        call:
            sub_0800431C(o, id, 0);
            break;
        case 3: sub_0800431C(o, 0x26B, 0); break;
        }
    }
    if (o->f70 == *(s8 *)(D_03000A18 + 0x12C)) {
        s32 v = D_0801F058[D_030032AA];
        o->f112 = ((v * 9) >> 6) + 0x100;
        D_030032AA -= 4;
    } else {
        s16 *p = &o->f112;
        s16 v = *p;
        s16 c;
        if (v != 0x100) {
            c = 0x100;
            if (v <= 0xFF) {
                *p += 4;
                if (*p <= c) goto end;
            } else {
                if (v <= c) goto end;
                *p -= 4;
                if (*p > 0xFF) goto end;
            }
            *p = c;
        }
end:;
    }
}
