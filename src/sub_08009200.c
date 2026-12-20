#include "common.h"

typedef struct Obj {
    u8 pad0[0x20]; s32 pos[3]; u8 pad1[0x90-0x2C]; struct Obj *hit;
    u8 pad2[0xA4-0x94]; s32 f_A4; u8 pad3[0xAC-0xA8]; struct Obj *next;
    u8 pad4[0xBC-0xB0]; u8 *box; u8 pad5[0x125-0xC0]; u8 active;
} Obj;
extern Obj *D_030032BC;

s32 sub_08009200(Obj *a) {
    Obj *self = a;
    Obj *o = D_030032BC;
    s32 al[3], ah[3], bl[3], bh[3];
    s32 *b = (s32 *)(a->box + 0x10);
    al[0] = b[0] + a->pos[0];
    al[1] = b[1] + a->pos[1];
    al[2] = b[2] + a->pos[2];
    ah[0] = b[3] + a->pos[0];
    ah[1] = b[4] + a->pos[1];
    ah[2] = b[5] + a->pos[2];
    if (a->f_A4 != 0) return 0;
    while (o != 0) {
        if (o->active != 0 && a != o) {
            s32 *c = (s32 *)(o->box + 0x10);
            bl[0] = c[0] + o->pos[0];
            bl[1] = c[1] + o->pos[1];
            bl[2] = c[2] + o->pos[2];
            bh[0] = c[3] + o->pos[0];
            bh[1] = c[4] + o->pos[1];
            bh[2] = c[5] + o->pos[2];
            if (al[0] < bh[0] && bl[0] < ah[0] && al[2] < bh[2] && bl[2] < ah[2] && al[1] >= bh[1] && bl[1] >= ah[1]) {
                self->hit = o;
                return 1;
            }
        }
        o = o->next;
    }
    return 0;
}
