#include "common.h"

typedef struct {
  u8 pad0[0x50];
  u32 mood;
  u8 pad54[0x70 - 0x54];
  s32 slot;
  u8 pad74[0x100 - 0x74];
  u16 ticks;
  s16 frame;          /* 8.8 animation position */
  u8 pad104[0x127 - 0x104];
  u8 animEnded;
  u8 pad128[0x12C - 0x128];
  u8 frameCount;
  u8 pad12D[0x132 - 0x12D];
  u8 animLooped;
} Object;
extern u8 sub_08000DC8();                      /* random byte */
extern int sub_0800431C(void *, s32, s32);     /* sets an object's animation */
extern s32 sub_08019488(u16, u8);              /* signed modulo */
extern u32 D_03005ED8;                         /* mood all the objects should show */
extern u8 D_03005EDC;                          /* number of slots in play */
inline s32 ToFrame(s32 index)
{
  return index << 8;
}

/* Animates one of a row of characters: restarts its idle, sometimes fidgets, and follows the shared mood when an animation loops. */
void sub_0800BC3C(Object *obj)
{
  s32 frame;
  int anim;
  u32 oldMood = obj->mood;
  int newMood;
  if (obj->slot < ((s32) D_03005EDC))
  {
    if (obj->animEnded != 0)
    {
      s32 r;
      sub_0800431C(obj, 0xBB, 0x1E);
      r = sub_08019488(obj->ticks, obj->frameCount);
      frame = (r << 7) << 1;
      obj->frame = frame;
    }
    if (obj->animLooped != 0)
    {
      if (sub_08000DC8() <= 0x1F)
      {
        u32 mood = obj->mood;
        if ((mood != 3) && (mood != 0))
        {
          sub_0800431C(obj, 0xBC, 0x1E);
          obj->frame = 0;
          obj->mood = (newMood = 3);
        }
      }
      if (obj->animLooped != 0)
      {
        u32 mood = D_03005ED8;
        obj->mood = mood;
        switch (mood)
        {
          case 0:
            if (oldMood != mood)
          {
            s32 r;
            sub_0800431C(obj, 0xBB, 0x1E);
            r = sub_08019488(obj->ticks, obj->frameCount);
            obj->frame = ToFrame(r);
          }
            break;

          case 1:
            if (oldMood != 1)
          {
            s32 r;
            sub_0800431C(obj, anim = 0xBD, 0x1E);
            r = sub_08019488(obj->ticks, obj->frameCount);
            obj->frame = ToFrame(r);
          }
            break;

          case 2:
            if (oldMood != 2)
          {
            s32 r;
            sub_0800431C(obj, 0xBE, 0x1E);
            r = sub_08019488(obj->ticks, obj->frameCount);
            obj->frame = ToFrame(r);
          }
            break;

        }

      }
    }
    obj->ticks++;
  }
}
