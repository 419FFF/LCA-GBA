#include "common.h"

extern void sub_08003474(u32);
extern u32 D_03004314[];
extern u8 D_0300652C;
void sub_08015690(void){u16 i;if(D_0300652C){for(i=0;i<8;i++)sub_08003474(D_03004314[i]);}D_0300652C=0;}
