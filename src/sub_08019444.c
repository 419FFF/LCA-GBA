#include "common.h"

extern s32 __gedf2(f64, f64); extern f64 __muldf3(f64, f64); extern u32 sub_0801A324(f64);
u32 sub_08019444(f64 x) { if (__gedf2(x,2147483648.0)>=0) { f64 y=__muldf3(x,-2147483648.0); return sub_0801A324(y)+0x80000000; } else return sub_0801A324(x); }
