#include "common.h"

typedef struct { u8 pad[0x78]; s32 values[64]; } Obj;
extern Obj *D_030032B8;
extern s32 *D_030001C8;
extern void sub_080116A4(void *, u32);
extern s32 sub_080193AC(s32, s32);
void sub_08008058(u8 *a) { Obj *p=D_030032B8; if(p->values[a[0]] >= (s32)a[1]) sub_080116A4((u8 *)p+0xE4,a[2]); }
void sub_08008084(u8 *a) { Obj *p=D_030032B8; if(p->values[a[0]] <= (s32)a[1]) sub_080116A4((u8 *)p+0xE4,a[2]); }
void sub_08007FA0(u8 *a) { s32 v=D_030001C8[a[0]]; if(a[0]==1)v=sub_080193AC(v,0x258); if(v <= (s32)a[1])sub_080116A4((u8 *)D_030032B8+0xE4,a[2]); }
