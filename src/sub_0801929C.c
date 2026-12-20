#include "common.h"

extern const s16 D_08033DCC[];
void sub_0801929C(s32 *p) {
 u32 table=(u32)D_08033DCC;
 u32 x=p[0x54/4]; s32 v;
 v=*(s16 *)(table + ((x&0x3f)<<1));
 p[0x34/4]=(p[0x50/4]*v)>>5;
 p[0x54/4]=x+p[0x4c/4];
}
