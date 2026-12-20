#include "common.h"

typedef struct 
{
  s32 a0;
  s32 a4;
  s32 a8;
  u8 pad0C[8];
  s32 out14;
  s32 out18;
  s32 out1C;
  u8 pad20[0x44];
  s32 flags;
  u8 pad68[0x40];
  struct Ch *child;
  u8 padAC[0x92];
  u8 copy;
} Obj;
struct Ch
{
  s32 a0;
  s32 a4;
  s32 a8;
  u8 pad0C[0x14];
  s32 a20;
  s32 a24;
  s32 a28;
  s32 a2C;
  s32 a30;
  s32 a34;
  u8 pad38[0x0C];
  s32 a44;
  s32 a48;
  s32 a4C;
  u8 pad50[0xDB];
  u8 gate;
  u8 pad12C[0x12];
  u8 copy;
};
void sub_08004FDC(Obj *a)
{
  struct Ch *c = a->child;
  if ((c == 0) || (c->gate == 0))
  {
    return;
  }
  if (a->flags & 0x40)
  {
    a->out14 += c->a2C + c->a44;
    a->out18 += c->a30 + c->a48;
    a->out1C += c->a34 + c->a4C;
  }
  else
  {
    a->out14 = a->a0 - (c->a0 - c->a20);
    a->out18 = a->a4 + (c->a24 - c->a4);
    a->out1C = a->a8 - (c->a8 - c->a28);
  }
  if (a->flags < 0)
  {
    a->copy = a->child->copy;
  }
}
