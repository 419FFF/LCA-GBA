#include "common.h"

extern void sub_0800431C(void*,u16,u16); extern void sub_08003474(void*); extern u8 D_03006523;
void sub_0801536C(u8*p){u32 i;u8*t;u16 x;u8 y;i=*(u32*)(p+0x70);t=(u8*)0x08033D02;x=*(u16*)(t+4*i);y=t[4*i+2];sub_0800431C(p,x,15);p[0x128]=y;p[0x13e]=4;if(*(volatile u8*)0x03006523==0)sub_08003474(p);}
extern u8 sub_08000DC8(void);
void sub_0801561C(u8*p){if((*(volatile u32*)0x030009D8&7)==0){p[0x20]=sub_08000DC8();p[0x24]=sub_08000DC8();}}
void sub_0801564C(u8*p){u8*q;u32 x,y;q=*(u8**)0x03000A18;if(*(u32*)(q+12)&16){*(s32*)(p+0x20)=-64;}else{x=*(u32*)(p+0x14)+*(u32*)(p+0x2c);*(u32*)(p+0x14)=x;y=*(u32*)(p+0x18)+*(u32*)(p+0x30);*(u32*)(p+0x18)=y;*(s32*)(p+0x20)=x-*(u32*)(q+0x38);*(s32*)(p+0x24)=y-*(u32*)(q+0x3c);}}
void sub_08015690(void){u32 i;if(*(volatile u8*)0x0300652C){for(i=0;i<8;i++)sub_08003474(*(void**)(0x03004314+4*i));}*(volatile u8*)0x0300652C=0;}
