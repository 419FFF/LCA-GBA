#include "common.h"

extern s32 *D_030001C8;
void sub_08007ED4(u8 *a) {
 if(a[0]==1) D_030001C8[a[0]] -= (a[1]*5*15)<<3;
 else D_030001C8[a[0]] -= a[1];
 if(D_030001C8[0]) D_030001C8[0]=0;
}
