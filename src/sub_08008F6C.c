#include "common.h"

extern u32 D_030001C4; extern u8 D_030005CC[]; extern u8 D_0801F594[]; extern u32 D_030032B8;
void sub_0801AF24(void *,void *,void *,void *); void sub_080006FC(void *,u32,u32,u32,u32); void sub_080116A4(void *,u32);
void sub_08008F6C(u8 *a){u32 p=*((u32 *)&D_030032B8);if(*((u32 *)(p+0x64))&0x80000)sub_080116A4((void *)(p+0xe4),a[0]);}
void sub_08008FF0(u8 *a){u8 *p=D_030005CC;sub_0801AF24(p,a,0,0);sub_080006FC(p,a[0x20],a[0x21],14,0);}
void sub_08009024(u8 *a){u8 *p=D_030005CC;u32 v=*((u32 *)D_030001C4);sub_0801AF24(p,D_0801F594,(void *)(v+4*a[0]),0);sub_080006FC(p,a[1],a[2],14,0);}
void sub_080090A4(u8 *a){u8 *p=D_030005CC;u32 q=*((u32 *)&D_030032B8);u32 *tab=(u32 *)(q+0x78);u32 v=tab[a[0]];sub_0801AF24(p,D_0801F594,(void *)v,0);sub_080006FC(p,a[1],a[2],14,0);}
