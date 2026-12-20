#include "common.h"

extern u32 *D_030032B8;
extern u32 D_0801F564[];
void sub_0800863C(u8 *arg0) {
    u32 *base = D_030032B8;
    u32 value = D_0801F564[arg0[0]];
    base[0x74/4] = value;
    if (!value) { base[0x34/4]=value; base[0x30/4]=value; base[0x2C/4]=value; }
}
void sub_08008664(u8 *arg0) {
    u32 *base = D_030032B8;
    u32 flags = base[0x64/4];
    if (!arg0[0]) flags = flags | 0x00800000;
    else flags = flags & 0xFF7FFFFF;
    base[0x64/4] = flags;
}
void sub_0800847C(void) {}
void sub_0800843C(void) {}
