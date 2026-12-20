#include "common.h"

typedef struct { u8 pad[0x131]; u8 v; } S;
extern S *D_03000A18;
extern u32 D_03000A1C;
extern void sub_0800D2B0(u32);
void sub_0800835C(u8 *a)
{
  D_03000A18->v = *a;
  sub_0800D2B0(D_03000A1C);
}
