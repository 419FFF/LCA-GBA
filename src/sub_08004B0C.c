#include "common.h"

typedef struct 
{
  s32 a;
  s32 b;
  s32 c;
} Triple;
typedef struct 
{
  u8 pad[12];
  s32 x;
  s32 y;
  u8 pad2[12];
  Triple pos;
  u8 pad3[144];
  u8 *offset;
} Obj;
void sub_08004B0C(Obj *obj)
{
  Triple t = obj->pos;
  s32 a = t.a;
  s32 c = t.c;
  s32 x = (c + a) << 1;
  u8 *p;
  do
  {
    a -= c;
 do { a += t.b; obj->x = (x >>= 8); } while (0);
    obj->y = (a >>= 8);
    p = obj->offset;
    if (p)
    {
      obj->x = x - p[0];
      obj->y = a - p[1];
    }
  }
  while (0);
}
