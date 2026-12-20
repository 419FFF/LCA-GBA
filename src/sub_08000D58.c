#include "common.h"

extern int sub_08000410(int, unsigned int);
int sub_08000D58(unsigned int a){return sub_08000410(0x68,(u16)a);}
extern void sub_0801AE94(void *, int, int);
void sub_08000D6C(void){u16 *p=(u16*)0x03000A34;int i;u32 *q;sub_0801AE94((void*)0x03000A34,0,0x2854);for(i=0;i<=9;i++){p[i*4+3]|=0xffff;p[i*4+2]|=0xffff;} q=*(u32**)0x03000A18;*(u32*)((u8*)q+0x164)=*(u32*)((u8*)q+0x84+0x34*((u8*)q)[0x17]);}
int sub_08000DC8(void){volatile u16 *p=(u16*)0x03006554;volatile u8 *q=(u8*)0x030009CC;u8 *t=(u8*)0x0801EF58;u8 i;if(*p!=0)return 0x17;i=*q;*q=i+1;return t[i];}
