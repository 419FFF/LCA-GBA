#include "common.h"

typedef struct { u8 pad[0x78]; u32 values[64]; } Obj;
extern Obj *D_030032B8;
extern u32 *D_030001C8;
extern void sub_080116A4(void *, u32);
extern u32 sub_080193AC(u32, u32);
void sub_0800802C(u8 *a) { Obj *p=D_030032B8; if(p->values[a[0]]==a[1]) sub_080116A4((u8 *)p+0xE4,a[2]); }
void sub_08008058(u8 *a) { Obj *p=D_030032B8; if(p->values[a[0]]>=a[1]) sub_080116A4((u8 *)p+0xE4,a[2]); }
void sub_08008084(u8 *a) { Obj *p=D_030032B8; if(p->values[a[0]]<=a[1]) sub_080116A4((u8 *)p+0xE4,a[2]); }
void sub_08007FA0(u8 *a) { u32 v=D_030001C8[a[0]]; if(a[0]==1)v=sub_080193AC(v,0x258); if(v>a[1])sub_080116A4((u8 *)D_030032B8+0xE4,a[2]); }
