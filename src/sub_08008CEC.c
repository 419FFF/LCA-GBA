#include "common.h"

extern u32 *D_030032B8; extern u32 **D_03000A18; extern u32 **D_03000A1C; extern void sub_0800CB00(void *); extern void sub_080116A4(void *,u32);
void sub_08008BB4(u8 *a){u32 *o=D_030032B8,*b=*(u32 **)((u8 *)o+0xC4);s32 x=o[8],y=o[10];if(x>b[0]&&x<b[2]&&y>b[1]&&y<b[3])sub_080116A4((u8 *)o+0xE4,a[0]);}
void sub_08008BF4(u8 *a){u32 *o=D_030032B8,*b=*(u32 **)((u8 *)o+0xC4);s32 x=o[8],y=o[10];if(x<b[0]||x>b[2]||y<b[1]||y>b[3])sub_080116A4((u8 *)o+0xE4,a[0]);}
void sub_08008C34(u8 *a){if(*((u16 *)*D_03000A18+0x1A)==0){u32 *p=*D_03000A1C,*o=D_030032B8,*b=*(u32 **)((u8 *)o+0xC4);if(p[8]>b[0]&&p[8]<b[2]&&p[10]>b[1]&&p[10]<b[3])sub_080116A4((u8 *)o+0xE4,a[0]);}}
void sub_08008CEC(u8 *a){u8 *o=(u8 *)D_030032B8;if(*(u32 *)(o+0xA0))sub_080116A4(o+0xE4,a[0]);}
