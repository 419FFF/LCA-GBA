#include "common.h"

typedef struct G { u8 p0[0x162]; u16 targetAnim; u8 p1[0x17C - 0x164]; s32 animData; u8 p2[0x184 - 0x180]; s32 *animOffsets; } GameState;
typedef struct Obj {
    s32 x, y; u8 p0[0x20 - 8]; s32 posX, posY; u8 p1[0x50 - 0x28]; s32 frameValue, isLast;
    u8 p2[0x102 - 0x58]; u16 frame; u8 p3[0x122 - 0x104]; u8 unk122; u8 p4[0x128 - 0x123]; u8 unk128;
    u8 p5[0x138 - 0x129]; u8 flags;
} Object;
extern GameState *D_03000A18;   /* game state */
extern u16 D_03003FF8;          /* number of target pieces created */
extern u16 D_03003FFC;          /* number of pieces */
extern u16 D_0300402C;          /* frame value that doesn't count as a target */
Object *sub_08003528(s32);              /* allocates an object */
void sub_0800431C(Object *, s32, s32);  /* sets an object's animation */
u8 sub_0800AC14(s32 *);                 /* reads a byte and advances */
u16 sub_0800AC20(s32 *);                /* reads a halfword and advances */

/* Creates an object frozen on one frame of an animation, and keeps the halfword stored for that frame. */
Object *sub_0800F85C(s32 x, s32 y, u8 value128, s32 animId, s32 frame) {
    s32 cursor;
    u8 frameIndex;
    u16 animIndex;
    Object *obj = sub_08003528(0);
    obj->flags |= 4;
    obj->frame = frame << 8;
    sub_0800431C(obj, animId, 0);
    obj->x = x;
    obj->posX = x;
    obj->y = y;
    obj->posY = y;
    obj->unk128 = value128;
    obj->unk122 = 1;
    animIndex = animId;
    frameIndex = frame;
    cursor = D_03000A18->animData + D_03000A18->animOffsets[animIndex];
    sub_0800AC14(&cursor);
    sub_0800AC14(&cursor);
    sub_0800AC20(&cursor);
    cursor += frameIndex * 8;
    obj->frameValue = sub_0800AC20(&cursor);
    if ((s16)frame == D_03003FFC - 1)
        obj->isLast = 1;
    if (animId == D_03000A18->targetAnim && obj->frameValue != D_0300402C)
        D_03003FF8++;
    return obj;
}
