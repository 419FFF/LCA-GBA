#include "common.h"

extern void sub_0800AC60(u8,void *); void sub_080152E8(void){u32 **root=(u32**)0x03000A18;u8 *p=(u8*)*root;u8 value=p[0x14];u8 *q;u8 index;if(value<=14){p[0x14]=value+1;q=(u8*)*root;index=q[0x14];sub_0800AC60(index,q+342);}}
