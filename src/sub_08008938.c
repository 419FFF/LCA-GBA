#include "common.h"

typedef struct { u8 pad[0x64]; u32 flags; u8 rest[0x98]; } Obj;
extern Obj *D_03000A1C;
void sub_08008938(u8 *a) { if (a[0]) D_03000A1C->flags |= 0x40000000; else D_03000A1C->flags &= 0xBFFFFFFF; }
