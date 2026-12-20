#include "common.h"

u32 sub_0800AC14(u32 **p){u8 *q=(u8*)*p;u32 value=*q;*p=(u32*)(q+1);return value;}
u32 sub_0800AC20(u32 **p){u8 *q=(u8*)*p;u32 value=*(u16*)q;*p=(u32*)(q+2);return value;}
void sub_0800AC00(u32 *out,u32 **src){u32 *p=*src;u32 a=p[0],b=p[1];*src=p+2;out[0]=a;out[1]=b;}
extern void sub_0801AE34(void*,u32,u32,u32);
void sub_0800AC2C(u32 index,void *dst){u8 *g=(u8*)*(u32**)0x03000A18;u32 base=*(u32*)(g+0x18c);u32 v=*(u32*)(g+0x17c);u32 x=*(u32*)(base+(index>>6));u32 y=*(u32*)(g+0x17c);sub_0801AE34(dst,x+y,0x20,0);}
