#include "common.h"

extern void sub_080197D8(long long *, u32 *);
extern s32 sub_0801AD34(u32,u32,u32,u32);
s32 sub_0801A3E8(long long a) { u32 o[5]; u32 z; unsigned long long m; sub_080197D8(&a,o); m=*(unsigned long long *)&o[3]; z=(u32)(m>>30); if ((*(unsigned long long *)&o[3]&0x3fffffff)!=0) z|=1; return sub_0801AD34(o[0],o[1],o[2],z); }
