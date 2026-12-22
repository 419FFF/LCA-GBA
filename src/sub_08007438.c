#include "common.h"

typedef struct
{
  u8 p0[0x68]; u32 flags; u8 p1[0xDC - 0x6C]; void *effectCallback; u8 p2[0x110 - 0xE0];
  u16 angle; u16 scale;     /* scale holds the saved palette while flashing */
  u16 spinSpeed;            /* flashes left while flashing */
  u16 pulseSpeed; u8 p3[0x128 - 0x118]; u8 palette; u8 p4[0x133 - 0x129]; u8 affine;
} Object;
extern Object *D_030032B8;                      /* object the commands act on */
extern void sub_0800492C(Object *, void *);     /* set effect callback */
extern void sub_08005CE8(void);                 /* pulse */
extern void sub_08005DF4(void);                 /* flash */
extern void sub_080064F8(void);                 /* spin */

/* Starts or stops a visual effect on the current object; command is { effect, amount }. */
void sub_08007438(u8 *command)
{
  Object *new_var;
  switch (command[0])
  {
    case 1: /* pulse */
      D_030032B8->pulseSpeed = command[1];
      D_030032B8->affine = 1;
      D_030032B8->flags |= 0x300;
      sub_0800492C(D_030032B8, sub_08005CE8);
      break;
    case 2: /* spin */
      D_030032B8->spinSpeed = command[1];
      D_030032B8->scale = 0x100;
      D_030032B8->affine = 1;
      D_030032B8->flags |= 0x300;
      sub_0800492C(D_030032B8, sub_080064F8);
      break;
    case 3: /* spin the other way */
      D_030032B8->spinSpeed = -command[1];
      D_030032B8->scale = 0x100;
      D_030032B8->affine = 1;
      D_030032B8->flags |= 0x300;
      sub_0800492C(D_030032B8, sub_080064F8);
      break;
    case 4: /* flash */
      if (D_030032B8->effectCallback != sub_08005DF4)
      {
        D_030032B8->scale = D_030032B8->palette;
        D_030032B8->spinSpeed = command[1];
        sub_0800492C(D_030032B8, sub_08005DF4);
      }
      break;
    case 0: /* stop */
    default:
    {
      Object *obj = D_030032B8;
      obj->pulseSpeed = 0;
      obj->spinSpeed = 0;
      obj->affine = 0;
      obj = (new_var = D_030032B8);
      obj->angle = 0;
      obj->scale = 0;
      obj->flags &= ~0x300;
      sub_0800492C(obj, 0);
      break;
    }
  }
}
