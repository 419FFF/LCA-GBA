#include "common.h"

#define GAME_FLAG_SKIP_UPDATE 0x400

struct GameState {
    u8 unk0[0xC];
    u32 flags;
    u8 unk10[3];
    u8 countdown;     /* 0x13 */
    u8 unk14[0x10C];
    s32 frameCount;   /* 0x120 */
};
extern struct GameState *D_03000A18;
extern u16 D_03006554;
extern s32 D_030009D8;
extern void *D_030009DC;     /* optional per-frame callback */
extern u8 D_030009CC;
extern s32 D_030045DC[];
extern u16 D_03007FF8;       /* BIOS interrupt check flags */
extern void sub_080011F4(void);
extern void sub_08017A48(void);
extern void sub_08018084(void);
extern void sub_08019370(void *);  /* calls the function pointer */

/* VBlank interrupt handler: updates sound and the background, then advances the frame counters. */
void sub_080008B0(void) {
    sub_08018084();
    if (!(D_03000A18->flags & GAME_FLAG_SKIP_UPDATE)) {
        sub_080011F4();
        if (D_03006554 == 0 && !(D_030009D8 & 1) && D_03000A18->countdown != 0)
            D_03000A18->countdown--;
        if (D_030009DC != NULL)
            sub_08019370(D_030009DC);
    }
    sub_08017A48();
    if (D_03006554 == 0) {
        D_030009D8++;
        D_030009CC++;
        D_03000A18->frameCount++;
    } else {
        D_030045DC[1]++;
    }
    D_03007FF8 = 1;  /* acknowledge VBlank */
}
