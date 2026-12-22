#include "common.h"

extern struct GameObject *D_03000A1C; /* the player */
extern s32 sub_080193AC(s32, s32);     /* signed division */
extern u16 sub_0801934C(s16, s16);     /* BIOS ArcTan2 */

/* Sets the object's ground velocity directly away from the player and turns it to face that way. */
void sub_08005B0C(struct GameObject *obj)
{
    s32 delta[3];
    s32 dir[3];
    s32 dist, distX, distZ, dx, dz;
    s32 *dirOut;
    s32 angle;

    delta[0] = (dx = (obj->x - D_03000A1C->x) << 8);
    delta[2] = (dz = (obj->z - D_03000A1C->z) << 8);
    distX = D_03000A1C->x - obj->x;
    if (distX < 0)
        distX = -distX;
    distZ = D_03000A1C->z - obj->z;
    if (distZ < 0)
        distZ = -distZ;
    dist = distX + distZ;
    dirOut = dir;
    dirOut[0] = sub_080193AC(dx, dist);
    dirOut[2] = sub_080193AC(dz, dist);
    obj->velX = (dir[0] * obj->speed) / 256;
    obj->velZ = (dir[2] * obj->speed) / 256;
    angle = 0x16000 - sub_0801934C(dir[0], dir[2]);
    angle &= 0xFFFF;
    angle /= ANGLE_QUARTER;
    obj->direction = angle;
}
