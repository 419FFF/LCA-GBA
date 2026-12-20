#include "common.h"

extern void sub_08003474(void*); extern u32 sub_08000DC8(void);
void sub_0801561C(u32*p){if((*(volatile u32*)0x030009D8&7)==0){*(u32*)((u8*)p+0x20)=(u8)sub_08000DC8();*(u32*)((u8*)p+0x24)=(u8)sub_08000DC8();}}
void sub_08015690(void){u16 i;if(*(volatile u8*)0x0300652C){for(i=0;i<=7;i++)sub_08003474(*(void**)(0x03004314+4*i));}*(volatile u8*)0x0300652C=0;}
