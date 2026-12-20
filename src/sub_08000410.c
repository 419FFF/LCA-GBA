#include "common.h"

struct Ent
{
  u16 a;
  u16 b;
  void *p;
};
struct Cache
{
  u8 idx;
  u8 pad[3];
  struct Ent e[10];
};
struct Obj
{
  u8 pad[0x12C];
  s8 f12C;
};
extern struct Obj *D_03000A18;
extern struct Cache D_03000A34;
extern u8 D_0801F458[];
extern u8 D_0803D84C[];
extern void sub_08000344(void *, u16, u16, void *);
void *sub_08000410(u16 a, u16 b)
{
  u16 new_var;
  u16 i;
  u8 *buf;
  a = a + (D_0801F458[D_03000A18->f12C] * 0x69);
  for (i = 0; i < 10; i++)
  {
    new_var = D_03000A34.e[i].a;
    if ((new_var == a) && (D_03000A34.e[i].b == b))
    {
      return D_03000A34.e[i].p;
    }
  }

  buf = (((u8 *) (&D_03000A34)) + 0x54) + (D_03000A34.idx << 10);
  sub_08000344(D_0803D84C, a, b, buf);
  D_03000A34.e[D_03000A34.idx].a = a;
  D_03000A34.e[D_03000A34.idx].b = b;
  D_03000A34.e[D_03000A34.idx].p = buf;
  D_03000A34.idx++;
  if (D_03000A34.idx == 10)
  {
    D_03000A34.idx = 0;
  }
  return buf;
}
