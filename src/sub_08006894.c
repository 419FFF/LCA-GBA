#include "common.h"

struct PushedPlayer {
    u8 unk0[0x14];
    s32 x;
    s32 y;
    s32 z;
    s32 checkX;    /* point tested against the rectangle */
    s32 checkY;
    s32 checkZ;
};
struct SolidObject {
    u8 unk0[0xC4];
    s32 *bounds;   /* minX, minZ, maxX, maxZ */
};
extern struct PushedPlayer *D_03000A1C;
extern struct SolidObject *D_030032B8;
#define ABS(x) ((x) < 0 ? -(x) : (x))

/* Moves player 1 out of the current object's ground rectangle, through the nearest edge. */
void sub_08006894(void) {
    struct PushedPlayer *player = D_03000A1C;
    s32 bounds[4];
    s32 minDist[3], maxDist[3], push[3];
    struct SolidObject *object = D_030032B8;
    s32 dist, distZ;
    s32 *minDistP, *maxDistP;
    bounds[0] = object->bounds[0];
    bounds[1] = object->bounds[1];
    bounds[2] = object->bounds[2];
    bounds[3] = object->bounds[3];
    dist = player->checkX - bounds[0]; minDistP = minDist; if (dist < 0) dist = -dist; minDist[0] = dist;
    dist = player->checkX - bounds[2]; maxDistP = maxDist; if (dist < 0) dist = -dist; maxDist[0] = dist;
    dist = player->checkZ - bounds[1]; if (dist < 0) dist = -dist; minDistP[2] = dist;
    distZ = player->checkZ - bounds[3]; if (distZ < 0) distZ = -distZ; maxDistP[2] = distZ;
    if (minDist[0] < maxDist[0]) push[0] = minDist[0]; else push[0] = -maxDist[0];
    if (minDistP[2] < maxDistP[2]) push[2] = minDistP[2]; else push[2] = -maxDistP[2];
    if (ABS(push[0]) < ABS(push[2])) player->x -= push[0];
    else player->z -= push[2];
}
