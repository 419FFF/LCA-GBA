#include "common.h"

extern u32 *D_030001C4; extern u8 *D_030032B8;
extern void sub_080116A4(void *, u32);
void sub_08007EA4(u8 *a) { if ((s32)D_030001C4[a[0]] <= a[1]) sub_080116A4(D_030032B8+0xE4,a[2]); }
extern u32 *D_030001C8; extern u32 sub_080193AC(u32,u32);
void sub_08007ED4(u8 *a) {
    u8 id=a[0], n=a[1];
    if (id==1) D_030001C8[1] -= ((n*5)*15)<<3;
    else D_030001C8[id] -= n;
    if (D_030001C8[0]) D_030001C8[0]=0;
}
void sub_08007F28(u8 *a) { u8 id=a[0]; u32 v=D_030001C8[id]; if(id==1) v=sub_080193AC(v,0x258); if(v==a[1]) sub_080116A4(D_030032B8+0xE4,a[2]); }
void sub_08007F64(u8 *a) { u8 id=a[0]; u32 v=D_030001C8[id]; if(id==1) v=sub_080193AC(v,0x258); if(v>=a[1]) sub_080116A4(D_030032B8+0xE4,a[2]); }
