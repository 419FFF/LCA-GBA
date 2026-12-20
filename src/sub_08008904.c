#include "common.h"

typedef struct { u8 pad[0x64]; u32 flags; u8 rest[0x98]; } Obj;
extern Obj *D_030032B8;
void sub_08008904(u8 *a) { if (a[0]) D_030032B8->flags |= 0x40000000; else D_030032B8->flags &= 0xBFFFFFFF; }
