#include "common.h"

void sub_0800FADC(void){}
typedef struct {u8 pad0[0x08]; u32 state; u8 padC[0x2C-0x0C-4]; u32 field2c; u8 pad30[4]; u32 field34;} S0;
void sub_0800F810(S0 *p){u32 *g=*(u32**)0x03000A18;s32 x=p->field2c /*placeholder*/;s32 a=*(s32*)((u8*)p+0xc)-*(s32*)((u8*)g+0x38);s32 b=*(s32*)((u8*)p+0x10)-*(s32*)((u8*)g+0x3c);if(a<=0){*(s32*)((u8*)p+0x34)=0;*(s32*)((u8*)p+0x2c)=0;}if(a>0xef){*(s32*)((u8*)p+0x34)=0;*(s32*)((u8*)p+0x2c)=0;}if(b<=0){*(s32*)((u8*)p+0x34)=0;*(s32*)((u8*)p+0x2c)=0;}if(b>0x9f){*(s32*)((u8*)p+0x34)=0;*(s32*)((u8*)p+0x2c)=0;}}
extern void sub_08003474(void*);
void sub_0800F76C(void){u32 *p=(u32*)0x030032BC;u32 *g=(u32*)0x03000A18;while(*p){u8 *x=(u8*)*p;if(x[0x125]&4)sub_08003474(x);p=(u32*)(x+0xac);}g[2]&=~0x40;}
void sub_08011304(void *p){u32 *g=*(u32**)0x03000A18;if((g[3]&0x10)==0){sub_08003474(p);}else{u8 x=*(u8*)0x03004002;s32 a=*(s32*)((u8*)p+(x?0x70:0x44));s32 b=*(s32*)((u8*)p+0x14);s32 c=b+((a-b)>>3);*(s32*)((u8*)p+0x14)=c;*(s32*)((u8*)p+0x20)=c>>8;*(s32*)((u8*)p+0x24)=(*(s32*)((u8*)p+0x18))>>8;}}
