#include "common.h"

typedef struct { s32 x, y, z; } V3;
typedef struct { s32 extent[3]; } Hitbox;
typedef struct { u8 p0[0x20]; V3 pos; u8 p1[0x34]; s32 floor; u8 p2[0x58]; Hitbox *hitbox; } Carrier;
typedef struct {
    u8 p0[0x14]; s32 newX; s32 newY; s32 newZ; s32 x; u8 p1[4]; s32 z; u8 p2[0x34]; s32 floor;
    u8 p3[0x44]; Carrier *carrier;
} Object;
s32 sub_0800ADC8(s32, s32);            /* floor height at (x, z) */
void sub_080048BC(Object *, void *);   /* move object to a position */

/* Puts the object on top of its carrier, shifting it away from each side where the floor is below the carrier's. */
void sub_0800C6D0(Object *object) {
    Carrier **carrier = &object->carrier;
    V3 center = (*carrier)->pos;
    s32 top = center.y + (*carrier)->hitbox->extent[2];
    if (sub_0800ADC8(center.x, center.z + 0x400) < (*carrier)->floor) {
        object->newZ -= 0x400;
        object->newY = top;
        sub_080048BC(object, &object->newX);
        object->floor = sub_0800ADC8(object->x, object->z);
    }
    if (sub_0800ADC8(center.x, center.z - 0x400) < (*carrier)->floor) {
        object->newZ += 0x400;
        object->newY = top;
        sub_080048BC(object, &object->newX);
        object->floor = sub_0800ADC8(object->x, object->z);
    }
    if (sub_0800ADC8(center.x + 0x400, center.z) < (*carrier)->floor) {
        object->newX -= 0x400;
        object->newY = top;
        sub_080048BC(object, &object->newX);
        object->floor = sub_0800ADC8(object->x, object->z);
    }
    if (sub_0800ADC8(center.x - 0x400, center.z) < (*carrier)->floor) {
        object->newX += 0x400;
        object->newY = top;
        sub_080048BC(object, &object->newX);
        object->floor = sub_0800ADC8(object->x, object->z);
    }
}
