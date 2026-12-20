#include "common.h"

extern u8 D_03006523; extern u8 *D_08033D02; extern u8 *D_08033CF8; extern u8 *D_03000A18;
extern void sub_08003474(void *); extern void sub_0800431C(void *,u16,u16); extern void sub_0800AC60(void *,u8);
void sub_08015350(void*p){if(D_03006523==1)sub_08003474(p);}
void sub_0801536C(u8*p){u32 i=*(u32*)(p+0x70);u16 a=*(u16*)(D_08033D02+4*i);u8 b=D_08033D02[4*i+2];sub_0800431C(p,a,15);p[0x128]=b;p[0x13e]=4;if(D_03006523==0)sub_08003474(p);}
void sub_08015310(u8*p){u32 i;u16 a;if(p[0x127]){i=*(u32*)(p+0x70);a=*(u16*)(D_08033CF8+2*i);sub_0800431C(p,a,0);}if(D_03006523==1)sub_08003474(p);}
void sub_080152E8(void){u8*p=D_03000A18;u8 v=p[0x14];if(v<=14){p[0x14]=v+1;sub_0800AC60(p+0x156,v+1);}}
