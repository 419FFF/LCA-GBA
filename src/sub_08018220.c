#include "common.h"

s32 sub_08018220(void) { s32 result=0; s32 flag=0; volatile u32 *p=(volatile u32 *)0x03005BC4; if ((p[0]&3)==1) flag=1; if (flag && p[14]) result=1; return result; }
