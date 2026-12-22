#include "common.h"

#define SIO_PLAYER_COUNT 2
#define SIO_PACKET_HALFWORDS 8
#define SIO_CHECKSUM_OK (-11)

typedef struct { u16 header[2]; u32 data[3]; } SioPacket;
typedef struct { u8 pad0[2]; u8 connectedFlags; u8 receivedFlags; u8 pad4[0x4C]; SioPacket *recvPackets[SIO_PLAYER_COUNT]; } SioState;
typedef struct { u32 words[3]; } SioData;
extern SioState D_030044CC;                             /* link cable state */
extern u32 sub_08019370(void *);                        /* take the newest receive buffers */
extern void sub_08019354(const void *, void *, u32);    /* CpuSet */
extern u8 D_0300434C[];

/* Copies each player's data from a valid received link packet and returns which players sent one. */
u8 sub_08016628(SioData *out)
{
    u8 status[4];
    s32 i;
    *(u32 *)status = sub_08019370(D_0300434C);
    D_030044CC.receivedFlags = 0;
    for (i = 0; i < SIO_PLAYER_COUNT; i++) {
        s32 checksum = 0;
        u32 j;
        for (j = 0; j < SIO_PACKET_HALFWORDS; j++) checksum += ((u16 *)D_030044CC.recvPackets[i])[j];
        if (status[i] != 0 && (s16)checksum == SIO_CHECKSUM_OK) {
            sub_08019354(D_030044CC.recvPackets[i]->data, &out[i], 0x04000003);
            D_030044CC.receivedFlags |= 1 << i;
        }
        {
            u32 zero = 0;
            sub_08019354(&zero, D_030044CC.recvPackets[i]->data, 0x05000003);
        }
    }
    D_030044CC.connectedFlags |= D_030044CC.receivedFlags;
    return D_030044CC.receivedFlags;
}
