#include "common.h"

void sub_0800AA5C(u32 a){(void)(a<<12);}
void sub_0800AB98(u32 limit){volatile u32 *counter=(u32*)0x03003E24;u32 value=*counter;if(value){value++;*counter=value;if(value>=limit){*counter=0;*((u8*)*(u32**)0x03000A18+0x23)=0;}}}
u32 sub_0800ABD0(u32 **p){u32 *q=*p;u32 value=*q;*p=q+1;return value;}
typedef struct {u32 a,b,c;} Triple;
void *sub_0800ABDC(void *dst,u32 **src){Triple temp;Triple *from=(Triple*)*src;temp=*from;*src=(u32*)(from+1);*(Triple*)dst=temp;return dst;}
