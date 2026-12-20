#include "common.h"

extern u8 D_08033D02[];extern void sub_08003474(void*);extern void sub_0800431C(void*,u16,u16);void sub_0801536C(u8*p){u8*tab=D_08033D02;u32 i=*(u32*)(p+0x70);u16 x=*(u16*)(tab+4*i);u8 y=tab[((i<<1)+1)<<1];sub_0800431C(p,x,15);p[0x128]=y;p[0x13e]=4;if(*(volatile u8*)0x03006523==0)sub_08003474(p);}
