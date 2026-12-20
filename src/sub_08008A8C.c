#include "common.h"

typedef struct { u8 pad[0xC]; u32 flags; } State;
typedef struct { u8 pad[0xC8]; void *src; } Object;
extern u8 *D_03000A18;
extern Object *D_030032B8;
void sub_08008A8C(void) { u32 *src=(u32 *)(*(u32 **)((u8 *)D_030032B8+0xC8))+3; u32 *dst=(u32 *)(D_03000A18+0x68); struct Triple { u32 a,b,c; }; *(struct Triple *)dst=*(struct Triple *)src; *(u32 *)(D_03000A18+0x0C)|=3; }
void sub_08008B10(u8 *arg0) { if (*(u32 *)(D_03000A18+0x0C)&0x200) { struct Obj2 { u8 pad[0x13C]; u8 value; }; ((struct Obj2 *)D_030032B8)->value=*arg0; } }
