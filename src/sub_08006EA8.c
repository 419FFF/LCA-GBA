#include "common.h"

struct B { u8 pad[0x98]; struct B *next; u8 x[0x6a]; u16 id; };
struct A { u8 p[0x1f]; u8 f; u8 q[0xa]; u16 f2a; u8 z[0x18c]; struct B *f1b8; struct B *f1bc; };
extern struct B *D_030032B0;
extern struct A *D_03000A18;
void sub_08006EA8(void *arg)
{
  struct B *p = D_030032B0;
  u8 *a = arg;
  struct A *obj;
  u32 time;
  D_03000A18->f = 0;
  D_03000A18->f1bc = D_03000A18->f1b8;
  while (p != 0) {
    if (p->id == a[0]) {
      D_03000A18->f1b8 = p;
      break;
    }
    p = p->next;
  }
  obj = D_03000A18;
  time = a[1];
  obj->f2a = time * 4;
  if (time == 0)
    obj->f2a = 0xffff;
}
