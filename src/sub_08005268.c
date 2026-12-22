#include "common.h"

extern int abs(int);
typedef struct { u8 pad0[0x20]; s32 pos[3]; s32 vel[3]; u8 pad1[0x64 - 0x38]; u32 flags; u8 pad2[0x74 - 0x68]; s32 speed; u8 pad3[0x13E - 0x78]; u8 facing; } Object;
#define OBJECT_FLAG_KEEP_VELOCITY 0x20000
u16 sub_0801934C(s16, s16);     /* ArcTan2 */
s32 sub_080193AC(s32, s32);     /* divide */

/* Heads an object towards a target point at its speed, and turns it to face that way (one of 4 directions). */
void sub_08005268(Object *object, s32 *target)
{
    s32 delta[3];
    s32 heading[3];
    s32 x, y, z;
    s32 sum;
    s32 dx;
    int distance;
    s32 *new_var;
    s32 dy;
    s32 headingY;
    dx = (delta[0] = (target[0] - object->pos[0]) << 8);
    dy = (delta[1] = (target[1] - object->pos[1]) << 8);
    new_var = target;
    delta[2] = (new_var[2] - object->pos[2]) << 8;
    sum = abs(object->pos[0] - target[0]) + abs(object->pos[1] - target[1]) + abs(object->pos[2] - target[2]);
    distance = sum;
    if (distance != 0)
    {
        s32 *out = heading;
        out[0] = sub_080193AC(dx, distance);
        headingY = sub_080193AC(dy, distance);
        out[1] = headingY;
        do {
            out[2] = sub_080193AC(delta[2], distance);
        } while (0);
        if (!(object->flags & OBJECT_FLAG_KEEP_VELOCITY))
        {
            object->vel[0] = (heading[0] * object->speed) / 256;
            object->vel[1] = (headingY * object->speed) / 256;
            object->vel[2] = (heading[2] * object->speed) / 256;
        }
        {
            s32 *v = heading;
            if (v[0] != 0 || v[2] != 0)
            {
                s32 angle = (0x16000 - sub_0801934C(v[0], v[2])) & 0xFFFF;
                angle /= 0x4000;
                object->facing = angle;
            }
        }
    }
    else
    {
        object->vel[0] = distance;
        object->vel[1] = distance;
        object->vel[2] = distance;
    }
}
