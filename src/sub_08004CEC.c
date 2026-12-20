#include "common.h"

typedef struct { s32 a; s32 b; } E;
extern u16 D_03003D20;
extern E *D_030032CC;
void sub_08004CEC(s32 arg)
{
  D_030032CC[D_03003D20++].b = arg;
}
