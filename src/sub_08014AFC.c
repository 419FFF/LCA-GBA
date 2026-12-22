#include "common.h"

struct S14AFC { u8 pad[0x1a8]; u8 *unk1A8; };
extern struct S14AFC *D_03000A18;
extern int sub_080148A4(u8 *, u8 **);
u8 sub_08014AFC(void)
{
    return sub_080148A4(D_03000A18->unk1A8, &D_03000A18->unk1A8);
}
