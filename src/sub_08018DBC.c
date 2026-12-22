#include "common.h"

struct S18DBC { u32 flags; u8 pad[0x34]; s32 unk38; s32 unk3C; };
struct C18DBC { u8 pad[8]; s32 cmd; };

void sub_08018DBC(struct S18DBC *p, struct C18DBC *q)
{
    s32 v = q->cmd;

    if (v == 0)
        return;
    if ((u32)(v - 0x10) <= 0x40) {
        p->unk38 = v - 0x10;
    } else if ((u32)(v - 0x61) <= 0xE) {
        v -= 0x60;
        v *= 4;
        p->unk38 -= v;
        if (p->unk38 < 0)
            p->unk38 = 0;
    } else if ((u32)(v - 0x71) <= 0xE) {
        v -= 0x70;
        v *= 4;
        p->unk38 += v;
        if (p->unk38 > 0x40)
            p->unk38 = 0x40;
    } else if ((u32)(v - 0x81) <= 0xE) {
        p->unk38 -= v - 0x80;
        if (p->unk38 < 0)
            p->unk38 = 0;
    } else if ((u32)(v - 0x91) <= 0xE) {
        p->unk38 += v - 0x90;
        if (p->unk38 > 0x40)
            p->unk38 = 0x40;
    } else if ((u32)(v - 0xC0) <= 0xF) {
        p->unk3C = (v - 0xC0) * 8 - 0x40;
    } else if ((u32)(v - 0xD1) <= 0xE) {
        p->unk3C -= v - 0xD0;
        if (p->unk3C < -0x40)
            p->unk3C = -0x40;
    } else if ((u32)(v - 0xE1) <= 0xE) {
        p->unk3C += v - 0xE0;
        if (p->unk3C > 0x40)
            p->unk3C = 0x40;
    } else {
        return;
    }
    p->flags |= 0x10;
}
