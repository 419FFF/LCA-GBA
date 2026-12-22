#include "common.h"

typedef struct S { u8 p[0x16]; u16 playerCount; u16 playerId; } LinkState;
typedef struct R { u8 p[4]; u16 magic; } LinkPacket;
extern u16 D_03006552;          /* value to send to the other player */
extern u32 D_030045D0;          /* link status bits */
extern LinkState D_030045DC;
extern u16 D_030045D4;          /* mask of players expected */
extern u16 D_030045D6;          /* link interrupts have been set up */
extern u16 D_030045D8;          /* player id has been read */
extern u16 D_030045CC;
extern LinkPacket D_03004690;   /* received packet */
extern u32 D_04000128;          /* REG_SIOCNT */
extern u16 D_04000004;          /* REG_DISPSTAT */
extern s32 D_0203FFFC;
void sub_080166EC(void);
void sub_080168D0(s32);         /* exchanges a link packet */

/* Runs one step of the two-player link handshake: 0 when connected, otherwise 3, 4 or 5. */
s32 sub_08016754(u16 sendValue) {
    u32 present;
    D_03006552 = sendValue;
    sub_080168D0(0);
    present = D_030045D0 & 0xF;
    if (present == 3) {
        D_030045DC.playerCount = 2;
        D_030045D4 = present;
    } else {
        D_030045DC.playerCount = 0;
        D_030045D4 = 0;
    }
    if (D_030045DC.playerCount != 0) {
        if ((D_030045D0 & D_030045D4) == D_030045D4) {
            D_030045DC.playerId = (D_04000128 << 26) >> 30;
            D_030045D8 = 1;
        }
        if (D_030045DC.playerCount != 0) {
            if ((D_030045D0 & D_030045D4) == D_030045D4 && D_030045D8 != 0 && D_03004690.magic == 0x3923 && D_030045DC.playerId < D_030045DC.playerCount) {
                D_030045CC = 0;
                return 0;
            }
        }
    }
    if (D_030045D0 & 0x80) {
        if (D_030045D6 == 0) {
            D_04000004 = 0x28;
            D_0203FFFC = 1;
            sub_080166EC();
            D_030045D6 = 1;
        }
        return 4;
    }
    if (D_030045D8 != 0)
        return 5;
    return 3;
}
