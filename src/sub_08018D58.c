#include "common.h"

struct O18D58 {
    u32 flags; u8 pad04[0x1C]; u8 *unk20; s32 unk24; s32 unk28; u8 pad2C[8]; s32 unk34; u8 pad38[8];
    s32 unk40; u8 pad44[0x10]; s32 unk54; s32 unk58; s32 unk5C; s32 unk60; s32 unk64; s32 unk68; s32 unk6C;
    s32 unk70; s32 unk74; s32 unk78;
};
struct E18D58 { s32 cmd; s32 unk4; s32 unk8; s32 type; };

void sub_08018D58(struct O18D58 *o, struct E18D58 *e)
{
    s32 cmd = e->cmd;
    s32 type;

    if (cmd == 0)
        return;
    type = e->type;
    if (cmd == 0x61) {
        if (o->unk20[0x14] != 0)
            o->flags |= 4;
        else
            o->flags = 1;
    } else if (type != 3 && type != 5) {
        o->unk24 = cmd;
        o->unk28 = cmd;
        o->unk34 = 0;
        o->unk54 = 0;
        o->unk58 = 0xFFFF;
        o->unk5C = 0;
        o->unk68 = 0x40;
        o->unk60 = 0;
        o->unk64 = 0;
        o->unk6C = 0;
        o->unk78 = 0x20;
        o->unk70 = 0;
        o->unk74 = 0;
        o->flags = (o->flags & ~5) | 0x18;
    } else {
        o->unk40 = cmd;
    }
}
