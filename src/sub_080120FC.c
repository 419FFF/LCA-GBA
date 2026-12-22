#include "common.h"

struct Vec3 { s32 x, y, z; };
struct MapHeader { u8 pad[0x10]; s32 width; s32 height; }; /* size in 8px tiles */
struct Speaker { u8 pad[0xC]; s32 x; s32 y; };
struct Level { u8 pad[0x38]; s32 cameraX; s32 cameraY; u8 pad2[0x1B0-0x40]; struct Speaker *speaker; };
extern struct Level *D_03000A18; /* current level */
extern struct MapHeader *D_03003D3C; /* current map */
extern u8 D_03005EE9; /* camera has stopped moving */

/* Scrolls the camera a few pixels per frame toward the speaking actor, clamped to the map, and flags when it stops. */
void sub_080120FC(void)
{
  struct Vec3 maxStep, pos, target, step;
  struct Speaker *speaker = D_03000A18->speaker;
  maxStep.x = 3;
  maxStep.y = 2;
  pos.x = D_03000A18->cameraX;
  pos.y = D_03000A18->cameraY;
  target.x = speaker->x - 0x68;
  target.y = speaker->y - 0x38;
  step.x = target.x - pos.x;
  step.y = target.y - pos.y;
  step.x = step.x > maxStep.x ? maxStep.x : (step.x >= -maxStep.x ? step.x : -maxStep.x);
  step.y = step.y > maxStep.y ? maxStep.y : (step.y >= -maxStep.y ? step.y : -maxStep.x);
  D_03000A18->cameraX += step.x;
  D_03000A18->cameraY += step.y;
  if (D_03000A18->cameraX < 0) { step.x = 0; D_03000A18->cameraX = 0; }
  if (D_03000A18->cameraY < 0) { step.y = 0; D_03000A18->cameraY = 0; }
  if (D_03000A18->cameraX > (D_03003D3C->width - 0x20) * 8) { D_03000A18->cameraX = (D_03003D3C->width - 0x20) * 8; step.x = 0; }
  if (D_03000A18->cameraY > (D_03003D3C->height - 0x14) * 8) { D_03000A18->cameraY = (D_03003D3C->height - 0x14) * 8; step.y = 0; }
  if (step.x == 0 && step.y == 0) D_03005EE9 = 1;
  else D_03005EE9 = 0;
}
