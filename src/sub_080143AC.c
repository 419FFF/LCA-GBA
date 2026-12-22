#include "common.h"

struct Object
{
  u8 p0[0x24];
  s32 y;
  u8 p1[0x28];
  s32 playerId;
  u8 p2[0x18];
  s32 animFrame;
  s32 character;
  u8 p3[0x88];
  u16 newKeys;
};

#define DPAD_RIGHT 0x10
#define DPAD_LEFT  0x20
#define DPAD_UP    0x40
#define DPAD_DOWN  0x80
#define LEVEL_CHOICES 8

extern u8 D_030005CC[];       /* text buffer */
extern u8 D_08033CE8[];       /* player line format: label, number, character name */
extern u16 D_08033CB6[];      /* each character's voice sound */
extern u8 *D_03000A18;        /* game state; +0xDE holds each player's character */
extern u8 D_0300434A;         /* selected level choice */
extern s16 D_03004334[];      /* [1] local link player id */
extern u32 D_030009D8;        /* frame counter */
extern s32 sub_08000D58(s32); /* get localized string */
extern void sub_0800431C(struct Object *, s32, s32); /* set animation */
extern void sub_0801835C(s32, s32, s32);             /* play sound */
extern void sub_0801AF24(void *, void *, ...);       /* sprintf */
extern void sub_080006FC(void *, s32, s32, s32, s32); /* draw text */

inline u8 *inline_fn(int offset, struct Object *obj)
{
  return (u8 *) ((D_03000A18 + offset) + obj->playerId);
}

/* Update of one link player's character picker: shows the character's name and portrait; up/down changes character, and the first player's left/right changes level. */
void sub_080143AC(struct Object *obj)
{
  int firstRow;
  s32 changed = 0;
  s32 label;
  s32 frame;
  firstRow = 1;
  switch (obj->character)
  {
    case 0:
      sub_0800431C(obj, 1, 0x1E);
      label = sub_08000D58(8);
      sub_0801AF24(D_030005CC, D_08033CE8, label, obj->playerId + 1, sub_08000D58(9));
      break;

    case 1:
      sub_0800431C(obj, 0x14, 0x1E);
      label = sub_08000D58(8);
      sub_0801AF24(D_030005CC, D_08033CE8, label, obj->playerId + 1, sub_08000D58(10));
      break;

    case 2:
      sub_0800431C(obj, 0x51, 0x1E);
      label = sub_08000D58(8);
      sub_0801AF24(D_030005CC, D_08033CE8, label, obj->playerId + 1, sub_08000D58(11));
      break;

    case 3:
      sub_0800431C(obj, 0x6D, 0x1E);
      label = sub_08000D58(8);
      sub_0801AF24(D_030005CC, D_08033CE8, label, obj->playerId + 1, sub_08000D58(12));
      break;

    case 4:
      sub_0800431C(obj, 0x78, 0x1E);
      ;
      sub_0801AF24(D_030005CC, D_08033CE8, sub_08000D58(8), obj->playerId + 1, sub_08000D58(13));
      break;

  }

  if (obj->newKeys & DPAD_UP)
  {
    obj->character++;
    if (obj->character == 1)
    {
      obj->character = 2;
    }
    if (obj->character > 4)
    {
      obj->character = 0;
    }
    changed = 1;
  }
  if (obj->newKeys & DPAD_DOWN)
  {
    obj->character--;
    if (obj->character == 1)
    {
      obj->character--;
    }
    if (obj->character < 0)
    {
      obj->character = 4;
    }
    changed = 1;
  }
  if (changed)
  {
    sub_0801835C(D_08033CB6[obj->character], 0x3F, 0);
  }
  *inline_fn(0xDE, obj) = obj->character;
  if (obj->playerId == 0)
  {
    if (obj->newKeys & DPAD_RIGHT)
    {
      D_0300434A++;
      if (D_0300434A == LEVEL_CHOICES)
      {
        D_0300434A = 0;
      }
      sub_0801835C(0x1E, 0x3F, 0);
    }
    if (obj->newKeys & DPAD_LEFT)
    {
      D_0300434A--;
      if (D_0300434A == 0xFF)
      {
        D_0300434A = LEVEL_CHOICES - 1;
      }
      sub_0801835C(0x1E, 0x3F, 0);
    }
  }
  sub_080006FC(D_030005CC, -1, (s16) (((obj->y / 8) + firstRow) + obj->playerId), 0xF, 0);
  if (obj->playerId == D_03004334[1])
  {
    if ((D_030009D8 & 3) == 0)
    {
      obj->animFrame = (obj->animFrame + 1) & 7;
    }
  }
  else
  {
    obj->animFrame = 4;
  }
  frame = obj->animFrame;
  *(((u8 *) obj) + 0x13E) = frame;
}
