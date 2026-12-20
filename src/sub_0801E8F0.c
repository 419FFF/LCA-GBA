#include "common.h"

struct Ent { u32 key; u32 val; };

s32 sub_0801E8F0(u32 key)
{
    s32 i;
    for (i = 0; i < 20; i++)
        if (((struct Ent *)0x03005E18)[i].key == key)
            break;
    return i;
}
