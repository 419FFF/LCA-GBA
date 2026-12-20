#include "common.h"

typedef struct { u8 pad[0xC]; u32 flags; } State;
typedef struct { u8 pad[0xC8]; void *src; } Object;
extern u8 *D_03000A18;
extern Object *D_030032B8;
extern void *sub_08004A10(void *);
extern void sub_0801835C(u8, u8, u8);
void sub_08008AC0(void) { D_03000A18[0x132]=1; }
void sub_08008AD4(u8 *arg0) { if (*(u32 *)(D_03000A18+0x0C)&0x200) sub_0801835C(arg0[0],(u8)sub_08004A10(D_030032B8),0); }
void sub_08008A8C(void) { u32 *src=(u32 *)((u8 *)D_030032B8+0xC8); u32 *dst=(u32 *)(D_03000A18+0x68); dst[0]=src[3]; dst[1]=src[4]; dst[2]=src[5]; *(u32 *)(D_03000A18+0x0C)|=3; }
void sub_08008B10(u8 *arg0) { if (*(u32 *)(D_03000A18+0x0C)&0x200) *(u8 *)((u8 *)D_030032B8+0x13C)=arg0[0]; }
