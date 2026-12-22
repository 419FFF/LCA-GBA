#include "common.h"

struct Mover { u8 unk0[0x20]; s32 x; s32 y; s32 z; u8 unk2C[0x18]; s32 velX; s32 velY; s32 velZ; u8 unk50[0xEE]; s8 facing; };
extern u16 sub_0801934C(s16, s16);  /* ArcTan2 */
extern u16 sub_08019364(s32);       /* Sqrt */
extern s32 sub_080193AC(s32, u16);  /* signed divide */
extern void sub_08019558(u16, s32); /* unsigned divide */

/* Sets a unit (8.8) velocity and a four-way facing towards target. There is no return statement:
   the value of the last divide, distance / speed, is what is left to return. */
unsigned short sub_08004D8C(struct Mover *mover, s32 *target)
{
    s32 delta[3];
    s32 unit[3];
    s32 *unitPtr;
    u16 distance;
    s32 unitY;
    s32 angle;
    s32 speed = 0x100;

    delta[0] = target[0] - mover->x;
    delta[1] = target[1] - mover->y;
    delta[2] = target[2] - mover->z;
    distance = sub_08019364(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
    unitPtr = unit;
    unit[0] = sub_080193AC(delta[0] << 8, distance);
    unitY = sub_080193AC(delta[1] << 8, distance);
    unitPtr[1] = unitY;
    unitPtr[2] = sub_080193AC(delta[2] << 8, distance);
    if (unitY != 0)
    {
        if (unitY > 0)
            mover->velY = speed;
        else if (unitY < 0)
            mover->velY = -speed;
    }
    angle = 0x16000 - sub_0801934C(unit[0], unit[2]);
    angle &= 0xFFFF;
    mover->facing = angle / 0x4000;
    switch (mover->facing)
    {
    case 0:
        if (unit[2] != 0)
            mover->velZ = speed;
        break;
    case 1:
        if (unit[0] != 0)
            mover->velX = speed;
        break;
    case 2:
        if (unit[2] != 0)
            mover->velZ = -speed;
        break;
    case 3:
        if (unit[0] != 0)
            mover->velX = -speed;
        break;
    }
    sub_08019558(distance, speed);
}
