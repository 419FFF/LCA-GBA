#include "common.h"

extern u8 *D_03000A18;
extern u8 sub_0800AC14(u32 *);
extern u32 sub_0800ABD0(u32 *);
extern u32 sub_08000410(u32, u32);

u32 sub_08014074(u8 arg0, u32 arg1)
{
    struct { u8 pad[0x28]; u8 b[4]; u32 v[4]; u32 seed; } s;
    u8 *base = *(u8 **)&D_03000A18;
    s.seed = *(u32 *)(base + 0x17C) + (*(u32 **)(base + 0x18C))[arg0] + 0x28;
    s.b[0] = sub_0800AC14(&s.seed);
    s.b[1] = sub_0800AC14(&s.seed);
    s.b[2] = sub_0800AC14(&s.seed);
    s.b[3] = sub_0800AC14(&s.seed);
    s.v[0] = sub_0800ABD0(&s.seed);
    s.v[1] = sub_0800ABD0(&s.seed);
    s.v[2] = sub_0800ABD0(&s.seed);
    s.v[3] = sub_0800ABD0(&s.seed);
    return sub_08000410((u16)s.v[3], (u16)arg1);
}
