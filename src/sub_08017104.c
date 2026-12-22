#include "common.h"

typedef struct {
  u8 pad0[8]; u32 frame; u8 pad0C[0xC];
  u16 linked, waiting, sendFrame, countdown;
} LinkState;
extern LinkState D_030045DC;
extern vu16 D_03004604[16];      /* which frame each ring slot holds */
extern u16 D_03004624[2], D_0300462C[2]; /* each player's two new key words */
extern u16 D_03004634[2], D_0300463C[2]; /* the key words the game reads this frame */
extern vu16 D_030046D4[2][16];   /* ring of D_0300463C, per player */
extern vu16 D_03004754[2][16];   /* ring of D_03004634, per player */
extern s32 D_030046C4;

/* Picks both players' keys for this frame: directly when not linked, else from the 16-frame ring.
 * Returns nonzero when the frame can't run yet. */
s32 sub_08017104(void) {
    s32 stalled = 0;
    u32 i;
    u32 slot;
    if (D_030045DC.countdown != 0) D_030045DC.countdown--;
    if (D_030045DC.waiting == 0) {
        D_030045DC.sendFrame = D_030045DC.frame + 1;
        slot = D_030045DC.sendFrame & 0xF;
        if (D_030045DC.linked == 0) {
            for (i = 0; i < 2; i++) {
                D_03004634[i] = D_0300462C[i];
                D_0300463C[i] = D_03004624[i];
            }
            for (i = 0; i < 2; i++) {
                D_030046D4[i][slot] = D_0300463C[i];
                D_03004754[i][slot] = D_03004634[i];
            }
            D_03004604[slot] = D_030045DC.sendFrame;
        } else if (D_03004604[slot] == (u16)(D_030045DC.frame + 1)) {
            for (i = 0; i < 2; i++) {
                D_03004634[i] = D_03004754[i][slot];
                D_0300463C[i] = D_030046D4[i][slot];
            }
        } else {
            stalled = 1;
            D_030046C4 += 0x4000;
        }
    }
    return stalled | D_030045DC.waiting;
}
