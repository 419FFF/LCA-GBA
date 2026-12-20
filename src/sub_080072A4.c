#include "common.h"

struct S { u8 pad[0x15C]; u8 v; };
struct T { u8 pad[0x78]; u32 a; u32 b; };
extern struct S *D_03000A18;
extern struct T *D_030032B8;
extern u32 *D_030001C4;
void sub_080072A4(u8 *arg)
{
    switch (arg[0]) {
    case 0:
        D_03000A18->v = arg[1];
        break;
    case 1:
        D_03000A18->v = D_030032B8->a;
        break;
    case 2:
        D_03000A18->v = D_030032B8->b;
        break;
    case 3:
        D_03000A18->v = D_030001C4[arg[1]];
        break;
    }
}
