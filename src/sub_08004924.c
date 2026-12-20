#include "common.h"

extern void sub_08017934(void);extern void sub_08018104(u32);extern u8 *D_03000A18;extern u32 D_03005EBC;
void sub_08002EEC(u32 flag){u8 *p=D_03000A18;if(!flag){D_03005EBC=0x0203F000;sub_08017934();return;}if(p[0x1a]!=5&&p[0x11]!=0&&p[0x1d]!=0xff){D_03005EBC=0x0203F000;sub_08017934();D_03005EBC=0x0203F000;sub_08018104(p[0x1d]);}}
void sub_08002F44(u32 arg){u8 *p=D_03000A18;if(p[0x11]!=0&&p[0x1d]!=0xff){D_03005EBC=0x0203F000;sub_08017934();D_03005EBC=0x0203F000;sub_08018104(arg&0xff);}}
void sub_08002F80(void){D_03005EBC=0x0203F000;sub_08017934();}
void sub_08004924(u8 *p,u32 v){*(u32*)(p+0xd8)=v;}
