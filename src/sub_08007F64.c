#include "common.h"

extern s32 *D_030001C8; extern u8 *D_030032B8;
extern void sub_080116A4(void *, u32); extern s32 sub_080193AC(s32,s32);
void sub_08007ED4(u8 *a) {
 u8 id=a[0];
 if(id==1) D_030001C8[1] -= ((a[1]*5)*15)<<3;
 else D_030001C8[id] -= a[1];
 if(D_030001C8[0]) D_030001C8[0]=0;
}
void sub_08007F64(u8 *a) {
 s32 v=D_030001C8[a[0]];
 if(a[0]==1) v=sub_080193AC(v,0x258);
 if(v >= (s32)a[1]) sub_080116A4(D_030032B8+0xE4,a[2]);
}
