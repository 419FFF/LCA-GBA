#include "common.h"

typedef struct {
    u32 baud:2; u32 si:1; u32 sd:1; u32 id:2; u32 error:1; u32 enable:1;
    u32 unused11:4; u32 mode:2; u32 ifEnable:1; u32 unused15:1; u32 data:16;
} SioCnt;
typedef struct { u8 type; u8 state; u8 connected; u8 recvFlags; u8 pad[5]; u8 hardError; u8 startCounter; u8 sendFrameCounter; u8 pad2[8]; s32 f14; } MultiSio;
extern MultiSio D_030044CC;
extern void sub_080165B4(s32);
extern void sub_08016628(s32);

u32 sub_08016488(s32 sendp, s32 recvp)
{
    u32 bak = *(vu32 *)0x04000128;
    u32 recv, r;

    switch (D_030044CC.state) {
    case 0:
        {
        u8 id = bak & 0x30;
        if (!id) {
            u8 type = bak & 0x88;
            if (type != 8)
                break;
            {
                u8 si = bak & 4;
                if (!si && D_030044CC.f14 == -1) {
                    *(vu16 *)0x04000208 = si;
                    *(vu16 *)0x04000200 &= ~0x80;
                    *(vu16 *)0x04000200 |= 0x40;
                    *(vu16 *)0x04000208 = 1;
                    ((volatile SioCnt *)0x04000128)->ifEnable = 0;
                    *(vu16 *)0x04000202 = 0xC0;
                    *(vu32 *)0x0400010C = 0xA4FB;
                    D_030044CC.type = type;
                }
            }
        }
        }
        D_030044CC.state = 1;
    case 1:
        if (D_030044CC.connected) {
            if (D_030044CC.startCounter < 8)
                D_030044CC.startCounter++;
            else
                D_030044CC.state = 2;
        }
    case 2:
        sub_08016628(recvp);
        sub_080165B4(sendp);
    }
    D_030044CC.sendFrameCounter++;
    recv = D_030044CC.recvFlags;
    r = (D_030044CC.type == 8 ? 0x80 : 0) | recv | (D_030044CC.connected << 8)
        | (D_030044CC.hardError ? 0x1000 : 0);
    return (((bak << 26) >> 30) > 1 ? 0x2000 : 0) | r | ((D_030044CC.startCounter >> 3) << 15);
}
