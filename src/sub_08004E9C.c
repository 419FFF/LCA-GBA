#include "common.h"

typedef struct { s32 x, y, z; } Vec3;

enum { FACING_POS_Z, FACING_POS_X, FACING_NEG_Z, FACING_NEG_X };

typedef struct {
    u8 unk0[0x14]; Vec3 snapPos; s32 posX; s32 posY; s32 posZ; s32 velX, velY, velZ;
    u8 unk38[0xC]; s32 moveX, moveY, moveZ, legTime; u8 unk54[0x10]; u32 flags;
    u8 unk68[0x60]; Vec3 *waypoints; u8 unkCC[0x68]; u8 waypointCount; u8 waypointIndex; u8 unk136; u8 unk137[7]; s8 facing;
} PathMover;
extern s32 sub_08004D8C(PathMover *, Vec3 *);

/* Walks a looping waypoint path: starts the next leg when legTime is 0, else stops on reaching the waypoint. */
void sub_08004E9C(PathMover *mover) {
    Vec3 target;
    s32 legTime = mover->legTime;
    if (legTime == 0) {
        if (mover->unk136 == 0) mover->flags |= 0x80000;    /* leg started */
        mover->waypointIndex++;
        if (mover->waypointIndex >= mover->waypointCount) {
            mover->flags |= 0x40000;                        /* path looped */
            mover->waypointIndex = legTime;
        }
        target = mover->waypoints[mover->waypointIndex];
        mover->legTime = sub_08004D8C(mover, &target);
        mover->velZ = legTime;
        mover->velY = legTime;
        mover->velX = legTime;
        return;
    }
    target = mover->waypoints[mover->waypointIndex];
    switch (mover->facing) {
    case FACING_POS_Z:
        mover->moveX = 0;
        if (mover->posZ >= target.z) mover->moveZ = 0;
        break;
    case FACING_POS_X:
        mover->moveZ = 0;
        if (mover->posX >= target.x) mover->moveX = 0;
        break;
    case FACING_NEG_Z:
        mover->moveX = 0;
        if (mover->posZ <= target.z) mover->moveZ = 0;
        break;
    case FACING_NEG_X:
        mover->moveZ = 0;
        if (mover->posX <= target.x) mover->moveX = 0;
        break;
    }
    mover->moveZ = 0;
    if (mover->moveX == 0) {
        mover->flags |= 0x20000;                            /* arrived */
        mover->snapPos = mover->waypoints[mover->waypointIndex];
        mover->moveZ = 0;
        mover->moveY = 0;
        mover->moveX = 0;
        mover->legTime = -1;
    }
    mover->velX = mover->moveX;
    mover->velY = mover->moveY;
    mover->velZ = mover->moveZ;
}
