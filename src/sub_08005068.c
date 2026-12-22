#include "common.h"

struct Actor {
    u8 unk0[0x20];
    s32 x, y, z;
    u8 unk2C[0x18];
    s32 velX, velY, velZ;
    u8 unk50[0x24];
    s32 speed;
    u8 unk78[0xC6];
    s8 facing;
};
extern u16 sub_0801934C(s16, s16); /* BIOS ArcTan2 */
extern s32 sub_080193AC(s32, s32); /* signed division */
extern int abs(int);

/* Sets the actor's 3D velocity toward a point (Y at double rate) and turns it to face that way. */
void sub_08005068(struct Actor *actor, s32 *target)
{
    volatile s32 delta[3];
    volatile s32 dir[3];
    volatile s32 *dirOut;
    s32 dirX, dirY, dirZ, speed, dist;
    s32 angle;
    s32 dx, dy;

    delta[0] = (dx = (target[0] - actor->x) << 8);
    delta[1] = (dy = (target[1] - actor->y) << 8);
    delta[2] = (target[2] - actor->z) << 8;
    dist = abs(actor->x - target[0]) + abs(actor->y - target[1]) + abs(actor->z - target[2]);
    dirOut = &dir[0];
    dirOut[0] = sub_080193AC(dx, dist);
    dirOut[1] = (dirY = sub_080193AC(dy, dist));
    dirOut[2] = (dirZ = sub_080193AC(delta[2], dist));
    dirX = dir[0];
    speed = actor->speed;
    actor->velX = (dirX * speed) / 256;
    actor->velY = (dirY * speed) / 128;
    actor->velZ = (dirZ * speed) / 256;
    if ((dirX != 0) || (dirZ != 0))
    {
        angle = 0x16000 - sub_0801934C(dirX, dirZ);
        angle &= 0xFFFF;
        angle /= 0x4000;
        actor->facing = angle;
    }
}
