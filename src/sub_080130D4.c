#include "common.h"

typedef struct {
  u8 pad0[24]; s32 x18; s32 x1c; s32 x20; s32 x24; u8 pad28[112 - 40]; s32 symbol;
  u8 pad74[256 - 116]; u16 column; u8 pad102[296 - 258]; u8 x128; u8 pad129[302 - 297];
  u8 x12E; u8 pad12F[318 - 303]; u8 x13E;
} Object;
typedef struct { u8 pad[302]; u8 x12E; u8 pad2[342 - 303]; u8 code[1]; } Game;
typedef struct { u16 animation; u16 value; u16 c[4]; } Symbol;
extern u8 D_03005F92;       /* input locked */
extern s8 D_03005F93;       /* selected column */
extern u16 D_030009D0;      /* newly pressed keys */
extern Game *D_03000A18;
extern s32 D_0300410C;
extern u8 D_03005F98[];
extern Symbol D_08033C5C[];
extern u16 D_08033CB6[];    /* sound of each symbol */
extern void sub_08003474(void *);
extern void sub_0800431C(void *, u16, u8);      /* set animation */
extern void sub_0801835C(u16, s32, s32);        /* play sound */

/* Updates one column of a symbol dial: Up/Down cycle the selected column through five symbols and record its value. */
void sub_080130D4(Object *obj)
{
  if (((obj->x18 - obj->x24) << 8) < 0)
    obj->x18 = 0x60;
  else
    obj->x18 = 0x60;
  if (D_03005F92 == 0)
  {
    if (D_03005F93 == obj->column)
    {
      if (D_030009D0 & 0x40)
      {
        obj->symbol++;
        if (obj->symbol > 4)
          obj->symbol = 0;
        sub_0801835C(D_08033CB6[obj->symbol], 0x3F, 0);
      }
      if (D_030009D0 & 0x80)
      {
        obj->symbol--;
        if (obj->symbol < 0)
          obj->symbol = 4;
        sub_0801835C(D_08033CB6[obj->symbol], 0x3F, 0);
      }
      obj->x13E = D_03000A18->x12E;
      obj->x12E = 0;
    }
    else
    {
      obj->x13E = 4;
      obj->x12E = 15;
    }
  }
  else
  {
    obj->x13E = 4;
  }
  sub_0800431C(obj, D_08033C5C[obj->symbol].animation, obj->x12E);
  D_03000A18->code[obj->column] = D_08033C5C[obj->symbol].value;
  obj->x128 = obj->symbol;
  if (obj->symbol == 4)
    obj->x128 = 1;
  if (D_0300410C != (s32)D_03005F98)
    sub_08003474(obj);
}
