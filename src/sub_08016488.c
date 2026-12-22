#include "common.h"

typedef struct {
    u32 baud:2; u32 si:1; u32 sd:1; u32 id:2; u32 error:1; u32 enable:1;
    u32 unused11:4; u32 mode:2; u32 ifEnable:1; u32 unused15:1; u32 data:16;
} SioCnt;
typedef struct { u8 type; u8 state; u8 connected; u8 recvFlags; u8 pad[5]; u8 hardError; u8 startCounter; u8 sendFrameCounter; u8 pad2[8]; s32 sendBufCounter; } MultiSio;
extern MultiSio D_030044CC;
extern void sub_080165B4(s32);   /* MultiSioSendDataSet */
extern void sub_08016628(s32);   /* MultiSioRecvDataCheck */

/* MultiSioMain (link cable library): runs once per frame. The first player takes the parent role and
 * starts timer 3 to pace transfers; then data is exchanged. Returns the link status flags. */
u32 sub_08016488(s32 sendp, s32 recvp)
{
    u32 sioCnt = *(vu32 *)0x04000128;                 /* REG_SIOCNT */
    u32 recvFlags, status;

    switch (D_030044CC.state) {
    case 0:
        {
        u8 id = sioCnt & 0x30;
        if (!id) {
            u8 type = sioCnt & 0x88;
            if (type != 8)
                break;
            {
                u8 si = sioCnt & 4;
                if (!si && D_030044CC.sendBufCounter == -1) {
                    *(vu16 *)0x04000208 = si;         /* REG_IME */
                    *(vu16 *)0x04000200 &= ~0x80;     /* REG_IE: serial off */
                    *(vu16 *)0x04000200 |= 0x40;      /* REG_IE: timer 3 on */
                    *(vu16 *)0x04000208 = 1;
                    ((volatile SioCnt *)0x04000128)->ifEnable = 0;
                    *(vu16 *)0x04000202 = 0xC0;       /* REG_IF */
                    *(vu32 *)0x0400010C = 0xA4FB;     /* REG_TM3CNT */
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
    recvFlags = D_030044CC.recvFlags;
    status = (D_030044CC.type == 8 ? 0x80 : 0) | recvFlags | (D_030044CC.connected << 8)
        | (D_030044CC.hardError ? 0x1000 : 0);
    return (((sioCnt << 26) >> 30) > 1 ? 0x2000 : 0) | status | ((D_030044CC.startCounter >> 3) << 15);
}
