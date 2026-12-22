#include "common.h"

#define SIN(a) D_0801F058[(a) & 0xFF]   /* 256 steps a turn, 256 = 1.0 */
#define COS(a) SIN(0x40 - (a))
typedef struct 
{
  s32 x;
  s32 y;
  s32 z;
} Vec3;
typedef struct 
{
  u8 p0[44];
  s32 velX;
  u8 p30[4];
  s32 velZ;
  u8 p38[12];
  s32 moveX;
  s32 moveY;
  s32 moveZ;
  u8 p50[100 - 80];
  s32 flags;
  u8 p68[140 - 104];
  Vec3 *facingDirs;
  u8 p90[294 - 144];
  u8 unk126;
  u8 p127[303 - 295];
  u8 unk12f;
  u8 p130[318 - 304];
  s8 facing;
} Actor;
typedef struct 
{
  u8 speed;
  u8 pitch;
  u8 unk2;
} LaunchParams;
extern Actor *D_030032B8;                           /* the player */
extern s16 D_0801F058[];                            /* sine table */
extern double sub_0801A2A8(s32);                    /* int to double */
extern double sub_08019B84(double, double);         /* double multiply */
extern s32 sub_0801A324(double);                    /* double to int */
extern void sub_08004924(Actor *, void *);          /* sets the actor's state */
extern void sub_08006510(void);
/* Launches the player at the given speed and pitch, along the direction for its facing. */
void sub_08007A94(LaunchParams *arg)
{
  Vec3 dir;
  s32 speed;
  Actor *player;
  s32 t;
  Actor **playerPtr;
  LaunchParams *params = arg;
  speed = sub_0801A324(sub_08019B84(sub_08019B84(sub_0801A2A8(arg->speed), 1024.0), 0.00390625));
  player = D_030032B8;
  dir.x = player->facingDirs[player->facing].x;
  dir.y = 0;
  dir.z = player->facingDirs[player->facing].z;
  t = dir.x * COS(arg->pitch);
  playerPtr = &D_030032B8;
  if (t <= (0 - 1))
  {
    t += 0xFF;
  }
  dir.x = t >> 8;
  dir.y = -SIN(arg->pitch);
  dir.z = (dir.z * COS(arg->pitch)) / 256;
  {
    player->velX = 0;
    player->velZ = 0;
    player->moveX = (speed * dir.x) / 128;
    player->moveY = (speed * dir.y) / 32;
    player->moveZ = (speed * dir.z) / 128;
    player->unk126 = params->unk2;
    if (((*playerPtr)->unk12f != 0) && (params->unk2 == 0))
    {
      (*playerPtr)->unk126 = 1;
    }
  }
  sub_08004924(*playerPtr, sub_08006510);
  (*playerPtr)->flags &= ~0x20000;
}
