#include "common.h"

typedef struct G { u8 p0[0x17C]; s32 animData; u8 p1[0x184 - 0x180]; s32 *animOffsets; } GameState;
typedef struct Obj {
    u8 p0[0x64]; u32 flags; u8 p1[0x8C - 0x68]; void *sizeTable; u8 p2[0xBC - 0x90]; s32 frameData; u8 p3[0xD0 - 0xC0]; s32 frames;
    u8 p4[0x102 - 0xD4]; u16 frame; u8 p5[0x12C - 0x104]; u8 frameCount; u8 bitDepth; u8 speed; u8 p6[0x132 - 0x12F]; u8 looped;
    u8 p7[0x13E - 0x133]; s8 direction;
} Object;
extern GameState *D_03000A18;   /* game state */
extern u8 D_0801EEC8[];         /* size table for 8bpp sprites */
extern u8 D_0801EF28[];         /* size table for 4bpp sprites */
u8 sub_0800AC14(s32 *);         /* reads a byte and advances */
s32 sub_0800AC20(s32 *);        /* reads a halfword and advances */

/* Points an object at animation `animId`, using the block of frames for the direction it faces. */
void sub_0800431C(Object *obj, s32 animId, u8 speed) {
    s32 cursor;
    cursor = D_03000A18->animData + D_03000A18->animOffsets[animId];
    obj->looped = 0;
    obj->speed = speed;
    obj->frameCount = sub_0800AC14(&cursor);
    obj->bitDepth = sub_0800AC14(&cursor);
    if ((sub_0800AC20(&cursor) << 16) != 0)
        obj->flags |= 1;
    else
        obj->flags &= ~1;
    obj->frames = cursor;
    cursor += (obj->frameCount * 8 + 0x28) * obj->direction;
    obj->frameData = cursor + obj->frameCount * 8;
    if ((obj->frame >> 8) >= obj->frameCount) {
        obj->frame = 0;
        obj->looped = 1;
    }
    switch (obj->bitDepth) {
    case 4:
        obj->sizeTable = D_0801EF28;
        break;
    case 8:
        obj->sizeTable = D_0801EEC8;
        break;
    default:
        obj->sizeTable = D_0801EF28;
        break;
    }
}
