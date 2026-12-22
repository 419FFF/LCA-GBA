#include "common.h"

typedef struct {
    u8 pad00[0x20]; s32 x, y, z;
    s32 velX, velY, velZ;
    u8 pad38[0x64 - 0x38]; u32 flags;
    u8 pad68[0x74 - 0x68]; s32 speed;
    u8 pad78[0x13E - 0x78]; s8 direction;
} MovingObject;

#define OBJ_FLAG_KEEP_VELOCITY 0x20000
#define ANGLE_QUARTER 0x4000

extern s32 sub_080193AC(s32, s32);      /* divide */
extern u16 sub_0801934C(s16, s16);      /* ArcTan2 */

/* Heads an object toward a target on the ground plane: sets its velocity and one of four facing directions. */
void sub_08005364(MovingObject *obj, s32 *target)
{
    s32 delta[3];
    s32 unit[3];
    s32 dist, distX, distZ, dx, dz, angle;
    s32 *out;

    delta[0] = (dx = (target[0] - obj->x) << 8);
    delta[2] = (dz = (target[2] - obj->z) << 8);
    distX = obj->x - target[0];
    if (distX < 0)
        distX = -distX;
    distZ = obj->z - target[2];
    if (distZ < 0)
        distZ = -distZ;
    dist = distX + distZ;       /* manhattan distance */
    if (dist != 0)
    {
        out = unit;
        out[0] = sub_080193AC(dx, dist);
        out[2] = sub_080193AC(dz, dist);
        if (!(obj->flags & OBJ_FLAG_KEEP_VELOCITY))
        {
            obj->velX = (unit[0] * obj->speed) / 256;
            obj->velZ = (unit[2] * obj->speed) / 256;
        }
        if (unit[0] != 0 || unit[2] != 0)
        {
            angle = 0x16000 - sub_0801934C(unit[0], unit[2]);
            angle &= 0xFFFF;
            angle /= ANGLE_QUARTER;
            obj->direction = angle;
        }
    }
    else
    {
        obj->velX = dist;
        obj->velZ = dist;
    }
}
