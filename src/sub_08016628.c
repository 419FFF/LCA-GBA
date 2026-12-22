#include "common.h"

typedef struct { u16 h[2]; u32 data[3]; } Rec;
typedef struct { u8 p0[2]; u8 x2; u8 x3; u8 p4[0x4C]; Rec *ptr[2]; } St;
typedef struct { u32 w[3]; } Out;
extern St D_030044CC;
extern u32 sub_08019370(void *);
extern void sub_08019354(const void *, void *, u32);
extern u8 D_0300434C[];
u8 sub_08016628(Out *out)
{
    u8 status[4];
    s32 i;
    *(u32 *)status = sub_08019370(D_0300434C);
    D_030044CC.x3 = 0;
    for (i = 0; i < 2; i++) {
        s32 sum = 0;
        u32 j;
        for (j = 0; j < 8; j++) sum += ((u16 *)D_030044CC.ptr[i])[j];
        if (status[i] != 0 && (s16)sum == -11) {
            sub_08019354(D_030044CC.ptr[i]->data, &out[i], 0x04000003);
            D_030044CC.x3 |= 1 << i;
        }
        {
            u32 zero = 0;
            sub_08019354(&zero, D_030044CC.ptr[i]->data, 0x05000003);
        }
    }
    D_030044CC.x2 |= D_030044CC.x3;
    return D_030044CC.x3;
}
