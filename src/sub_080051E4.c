#include "common.h"

extern s32 sub_080193AC(s32, s32);
extern u16 sub_0801934C(s16, s16);
void sub_080051E4(u8 *o, s32 *t) {
 s32 a[3], b[3], d, dx, dz, r, ax, az;
 s32 *p;
 ax=(t[0]-*(s32 *)(o+0x20))<<8; a[0]=ax;
 az=(t[2]-*(s32 *)(o+0x28))<<8; a[2]=az;
 dx=*(s32 *)(o+0x20)-t[0]; if(dx<0) dx=-dx;
 dz=*(s32 *)(o+0x28)-t[2]; if(dz<0) dz=-dz;
 d=dx+dz;
 p=&b[0];
 p[0]=sub_080193AC(ax,d);
 p[2]=sub_080193AC(az,d);
 r=(0x16000-sub_0801934C(p[0],p[2]))&0xFFFF;
 r/=0x4000;
 *(s8 *)(o+0x13E)=r;
}
