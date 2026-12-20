#include "common.h"

extern void sub_08017934(void); extern void sub_08018104(u32); void sub_08002EEC(u8 flag) { u8 *p; u8 type; if (flag) { p=*(u8 **)0x03000A18; if (p[0x1a]!=5) { type=p[0x1d]; if (p[0x11]!=0 && type!=0xff) { *(u32 *)0x03005EBC=0x0203F000; sub_08017934(); *(u32 *)0x03005EBC=0x0203F000; sub_08018104(type); } } } else { *(u32 *)0x03005EBC=0x0203F000; sub_08017934(); } }
