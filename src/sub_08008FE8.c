#include "common.h"

extern u32 D_030001C4;
extern u8 D_030005CC[];
extern u8 D_0801F594[];
void sub_0801AF24(void *, void *, void *, void *);
void sub_080006FC(void *, u32, u32, u32, u32);
void sub_08009024(u8 *a){u8 *p; u32 v;p=D_030005CC;v=*((u32 *)D_030001C4);sub_0801AF24(p,D_0801F594,(void *)(v+4*a[0]),0);sub_080006FC(p,a[1],a[2],14,0);}
void sub_08008FF0(u8 *a){u8 *p;p=D_030005CC;sub_0801AF24(p,a,0,0);sub_080006FC(p,a[0x20],a[0x21],14,0);}
void sub_08008FEC(void){}
void sub_08008FE8(void){}
