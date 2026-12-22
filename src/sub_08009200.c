#include "common.h"

typedef struct Object {
    u8 pad0[0x20]; s32 pos[3]; u8 pad1[0x90-0x2C]; struct Object *touching;
    u8 pad2[0xA4-0x94]; s32 linked; u8 pad3[0xAC-0xA8]; struct Object *next;
    u8 pad4[0xBC-0xB0]; u8 *frameData; u8 pad5[0x125-0xC0]; u8 solid;
} Object;
extern Object *D_030032BC;      /* head of the active object list */

/* Finds the first solid object whose box overlaps this one's and records it. Boxes are two corners (x, y, z) relative to the position; y runs the other way from x and z. */
s32 sub_08009200(Object *object) {
    Object *self = object;
    Object *other = D_030032BC;
    s32 start[3], end[3], otherStart[3], otherEnd[3];
    s32 *box = (s32 *)(object->frameData + 0x10);
    start[0] = box[0] + object->pos[0];
    start[1] = box[1] + object->pos[1];
    start[2] = box[2] + object->pos[2];
    end[0] = box[3] + object->pos[0];
    end[1] = box[4] + object->pos[1];
    end[2] = box[5] + object->pos[2];
    if (object->linked != 0) return 0;
    while (other != 0) {
        if (other->solid != 0 && object != other) {
            s32 *otherBox = (s32 *)(other->frameData + 0x10);
            otherStart[0] = otherBox[0] + other->pos[0];
            otherStart[1] = otherBox[1] + other->pos[1];
            otherStart[2] = otherBox[2] + other->pos[2];
            otherEnd[0] = otherBox[3] + other->pos[0];
            otherEnd[1] = otherBox[4] + other->pos[1];
            otherEnd[2] = otherBox[5] + other->pos[2];
            if (start[0] < otherEnd[0] && otherStart[0] < end[0] && start[2] < otherEnd[2] && otherStart[2] < end[2] && start[1] >= otherEnd[1] && otherStart[1] >= end[1]) {
                self->touching = other;
                return 1;
            }
        }
        other = other->next;
    }
    return 0;
}
