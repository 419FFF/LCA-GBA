#include "common.h"

struct Vec3 { s32 x; s32 y; s32 z; };
/* The fields of GameObject used here; moveX/moveZ are the velocity toward the target. */
typedef struct {
    u8 unk0[0x20]; s32 x, y, z; u8 unk2C[0x18]; s32 moveX, moveY, moveZ;
    u8 unk50[0x24]; s32 speed; u8 unk78[0xC6]; s8 direction;
} Mover;
extern s32 sub_080193AC(s32, s32); /* BIOS Div */
extern u16 sub_0801934C(s16, s16); /* BIOS ArcTan2 */

/* Turns an object to face the target on the x/z plane and sets its velocity toward it at its speed. */
void sub_08005140(Mover *obj, struct Vec3 *target)
{
  struct Vec3 delta, dir;
  struct Vec3 *dirPtr;
  s32 dist, absX, absZ, facing, dx, dz;
  delta.x = (dx = (target->x - obj->x) << 8);
  delta.z = (dz = (target->z - obj->z) << 8);
  absX = obj->x - target->x;
  if (absX < 0) absX = -absX;
  absZ = obj->z - target->z;
  if (absZ < 0) absZ = -absZ;
  dist = absX + absZ;
  dirPtr = &dir;
  dirPtr->x = sub_080193AC(dx, dist);
  dirPtr->z = sub_080193AC(dz, dist);
  facing = (0x16000 - sub_0801934C(dirPtr->x, dirPtr->z)) & 0xFFFF;
  facing /= ANGLE_QUARTER;
  obj->direction = facing;
  obj->moveX = (dirPtr->x * obj->speed) / 256;
  obj->moveZ = (dirPtr->z * obj->speed) / 256;
}
