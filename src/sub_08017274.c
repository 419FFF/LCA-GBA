#include "common.h"

extern volatile u8 D_030045DC[]; extern volatile u8 D_030044CC[]; extern volatile u8 D_03006554[];
s32 sub_0801736C(void){volatile u16 *p=(volatile u16 *)D_030045DC;if(p[0x22/2]>0x78){p[0x14/2]=1;return 1;}return 0;}
extern void sub_08016704(void); extern void sub_0801637C(void); extern void sub_080166EC(void);
void sub_0801733C(void){volatile u16 *p=(volatile u16 *)D_030045DC;sub_08016704();sub_0801637C();if(p[0x18/2]==0)D_030044CC[0]=8;sub_080166EC();p[0x1e/2]=1;}
void sub_08017318(void){if(*(volatile u16 *)D_03006554){*(volatile u32 *)D_030045DC=0;sub_08016704();*(volatile u16 *)D_03006554=0;}}
void sub_08017274(void){if(*(volatile u16 *)D_03006554){volatile u32 *p=(volatile u32 *)D_030045DC;u32 x=p[1];while(x==p[1]){}}}
