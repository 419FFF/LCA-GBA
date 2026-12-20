#include "common.h"

void sub_08000D10(u16 *p){u16 a=0x3ff^*(volatile u16 *)0x04000130;volatile u16 *d0=(volatile u16 *)0x030009D0;volatile u16 *ce=(volatile u16 *)0x030009CE;u16 b=a&~*ce;*d0=b;*ce=a;if(p){*(u16 *)((u8 *)p+0xfc)=b;*(u16 *)((u8 *)p+0xfe)=a;}}
