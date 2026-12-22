#include "common.h"

struct CurrentObject { u8 pad[0x68]; u32 spriteAttr; u8 pad2[0x112 - 0x6C]; s16 scale; u8 pad3[0x133 - 0x114]; u8 affine; };
struct Watched { u8 pad[0x64]; u32 flags; };
struct Object {
  u8 pad0[0xC];
  s32 screenX;
  s32 screenY;
  u8 pad14[0x20 - 0x14];
  s32 posX;
  s32 posY;
  u8 pad28[0x70 - 0x28];
  s32 savedSprite;
  u8 pad74[0xD0 - 0x74];
  s32 sprite;
  u8 padD4[0x110 - 0xD4];
  s16 angle;
  u8 pad112[0x127 - 0x112];
  u8 needsSetup;
  u8 unk128;
};
extern struct CurrentObject *D_030032B8;    /* object being updated */
extern struct Watched *D_03000A1C[];
extern struct { s16 a; s16 b; } D_03004334; /* b indexes D_03000A1C */
extern struct Object *D_030032D0;           /* object to point away from */
extern void sub_0800431C(void *, s32, s32); /* sets an object's animation */
extern u16 sub_0801934C(s16, s16);          /* ArcTan2 */
extern u16 sub_08019364(s32);               /* Sqrt */
extern s32 sub_080193AC(s32, s32);          /* Div */

/* Keeps a rotating pointer sprite aimed along the line from the target object, hiding it while the watched object has flag 0x100. */
void sub_0800C064(struct Object *obj)
{
  s32 dx, dy;
  u16 distance;
  s32 unitX, unitY;
  s32 angle;
  if (obj->needsSetup != 0)
  {
    sub_0800431C(obj, 0x24D, 0);
    obj->savedSprite = obj->sprite;
    obj->unk128 = 0xC;
    D_030032B8->affine = 1;
    D_030032B8->scale = 0x100;
    D_030032B8->spriteAttr |= 0x300;
    obj->posX = 0xDE;
    obj->posY = 0x9A;
  }
  if (D_03000A1C[D_03004334.b]->flags & 0x100)
    obj->sprite = 0;
  else
    obj->sprite = obj->savedSprite;
  dx = obj->screenX - D_030032D0->screenX;
  dy = obj->screenY - D_030032D0->screenY;
  distance = sub_08019364(dx * dx + dy * dy);
  unitX = sub_080193AC(dx << 8, distance);
  unitY = sub_080193AC(dy << 8, distance);
  angle = sub_0801934C(unitX, unitY) + 0x4000;
  angle /= 256;
  angle &= 0xFF;
  obj->angle = angle;
}
