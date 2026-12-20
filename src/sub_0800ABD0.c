#include "common.h"

void sub_0800AA5C(u32 a){(void)(a<<12);}
void sub_0800AB98(u32 n){volatile u32 *counter=(u32*)0x03003E24;u32 x=*counter;if(x!=0){x++;*counter=x;if(x>=n){*counter=0;*((u8*)*(u32**)0x03000A18+0x23)=0;}}}
u32 sub_0800ABD0(u32 **p){u32 *q=*p;u32 value=*q;*p=q+1;return value;}
void sub_0800ABDC(void *dst,u32 **src){u32 *p=*src;u32 a=p[0],b=p[1],c=p[2];*src=p+3;((u32*)dst)[0]=a;((u32*)dst)[1]=b;((u32*)dst)[2]=c;}
