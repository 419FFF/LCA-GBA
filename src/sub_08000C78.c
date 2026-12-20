#include "common.h"

extern unsigned int D_03005EBC,D_03000A30,D_02040000; extern volatile unsigned short D_04000130,D_030009D0,D_030009CE,D_03006554; extern unsigned int D_030045DC; extern void sub_08017238(void);
unsigned int sub_08000CCC(unsigned int n){unsigned int old;unsigned int x;old=D_03005EBC;x=(n+3)&~3;D_03005EBC=old+x;D_03000A30+=x;return old+x<D_02040000?old:0;}
void sub_08000D0C(void){}
void sub_08000D10(unsigned short*p){unsigned int a;unsigned int b;a=(D_04000130^0x3ff);b=a&~D_030009CE;D_030009D0=b;D_030009CE=a;if(p){p[-2]=b;p[-1]=a;}}
void sub_08000C78(void){if(D_03006554&&D_030045DC)sub_08017238();}
