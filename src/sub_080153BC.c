#include "common.h"

typedef struct { u8 p0[18]; u8 particleType; } Game;
typedef struct {
  u8 p0[20]; s32 worldX; s32 worldY; s32 x1c; s32 screenX; s32 screenY; s32 x28; s32 speedX; s32 speedY;
  u8 p34[258 - 52]; s16 frame; u8 p104[292 - 260]; u8 x124; u8 p125[296 - 293]; u8 x128;
  u8 p129[300 - 297]; u8 frameCount; u8 p12d[312 - 301]; u8 flags;
} Object;
extern Game *D_03000A18;
extern Object *D_03004314[];    /* the particle objects */
extern u8 D_0300652C;           /* particles exist */
extern u8 sub_08000DC8(void);                       /* random byte */
extern Object *sub_08003528(s32);                   /* spawn object */
extern void sub_0800431C(Object *, u16, s32);       /* set animation */
extern void sub_08004924(Object *, void *);         /* set update callback */
extern void sub_0801561C(void);                     /* update: jumps to random spots */
extern void sub_0801564C(void);                     /* update: drifts */
extern u32 sub_080195D0(u8, u8);                    /* modulo */

/* Spawns 8 background particles at random positions; the level's particle type picks how they move. */
void sub_080153BC(u16 animation)
{
  u16 i;
  Object *obj;

  for (i = 0; i < 8; i++)
  {
    obj = sub_08003528(0);
    if (D_03000A18->particleType == 3)
    {
      obj->screenX = obj->worldX = sub_08000DC8();
      obj->screenY = obj->worldY = sub_08000DC8();
      obj->speedX = (u8)sub_080195D0(sub_08000DC8(), 3) + 1;
      obj->speedY = sub_08000DC8() % 2 + 1;
      sub_08004924(obj, sub_0801564C);
      sub_0800431C(obj, animation, 10);
    }
    if (D_03000A18->particleType == 2)
    {
      obj->screenX = obj->worldX = sub_08000DC8();
      obj->screenY = obj->worldY = sub_08000DC8();
      sub_08000DC8();
      obj->speedX = 1;
      obj->speedY = sub_08000DC8() % 2 + 1;
      sub_08004924(obj, sub_0801564C);
      sub_0800431C(obj, animation, 0);
    }
    if (D_03000A18->particleType == 1)
    {
      obj->screenX = obj->worldX = sub_08000DC8();
      obj->screenY = obj->worldY = sub_08000DC8();
      sub_08004924(obj, sub_0801561C);
      sub_0800431C(obj, animation, 10);
    }
    {
      /* random starting frame */
      s32 r = ((s32 (*)(void))sub_08000DC8)();
      u8 *frameCount = &obj->frameCount;
      obj->frame = sub_080195D0(r, *frameCount) << 8;
    }
    obj->x128 = 13;
    obj->flags = 4 | obj->flags;
    D_03004314[i] = obj;
  }
  D_0300652C = 1;
}
