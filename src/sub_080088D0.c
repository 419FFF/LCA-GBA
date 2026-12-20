#include "common.h"

void sub_080088D0(u8*a){if(a[0]){u8*root=(u8*)0x030032B8;u32*p=*(u32**)root;p[0x19]|=0x20000000;}else{u8*root=(u8*)0x030032B8;u32*p=*(u32**)root;p[0x19]&=0xDFFFFFFF;}}
