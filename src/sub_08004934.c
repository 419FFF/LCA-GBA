#include "common.h"

extern void sub_08017934(void);extern void sub_08018104(u32);extern u8 *D_03000A18;extern u32 D_03005EBC;
void sub_08002EEC(u32 flag){u8 *p=D_03000A18;if(!flag){D_03005EBC=0x0203F000;sub_08017934();return;}if(p[0x1a]!=5&&p[0x11]!=0&&p[0x1d]!=0xff){D_03005EBC=0x0203F000;sub_08017934();D_03005EBC=0x0203F000;sub_08018104(p[0x1d]);}}
void sub_0800492C(u8 *p,u32 v){*(u32*)(p+0xdc)=v;}
void sub_08004934(u8 *p,u32 v){*(u32*)(p+0xe0)=v;}
s32 sub_0800493C(u8 *p,u32 index){u8 *g;u32 *a;u32 *b;g=D_03000A18;*(u32*)(p+0x58)=index;a=(u32*)(g+0x17c);b=(u32*)(g+0x188);return a[0]+b[index];}
