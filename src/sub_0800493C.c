#include "common.h"

extern u8 *D_03000A18;
s32 sub_0800493C(u8 *p,u32 index){*(u32*)(p+0x58)=index;return *(u32*)(D_03000A18+0x17c)+((u32*)(*(u32**)(D_03000A18+0x188)))[index];}
extern u32 D_030032BC;extern u16 D_03003D1A;
void sub_08004960(u8 *p){u8 *q=p+0x12b;u32 *prev=(u32*)(p+0xac);u32 *next=(u32*)(p+0xb0);if(*q==0){*next=D_030032BC;D_030032BC=(u32)p;*q=1;D_03003D1A++;}}
void sub_080049B4(u8 *p){u8 *q=p+0x12b;u32 *prev=(u32*)(p+0xac);u32 *next=(u32*)(p+0xb0);if(*q){if(*next){*(u32*)(*next+0xac)=*prev;}else D_030032BC=*prev;if(*prev)*(u32*)(*prev+0xb0)=*next;*q=0;D_03003D1A--;}}
extern u8 *D_03000A18; extern s32 *D_0801F548;
s32 sub_08004A10(s32 *p){s32 dx=p[3]-*(s32*)(D_03000A18+0x38);s32 dy=p[4]-*(s32*)(D_03000A18+0x3c);s32 a=dx-D_0801F548[0];s32 b=dy-D_0801F548[2];if(a<0)a=-a;if(b<0)b=-b;a=(a+b)>>2;if(a>63)a=63;return 63-a;}
