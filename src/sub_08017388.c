#include "common.h"

typedef struct {
    u32 pad0[2];
    u32 totalChannels;
    u32 padC[3];
    s32 clipTableMiddle;
    u32 clipTable;
    s32 clipArg;
    u32 pad24;
    u32 sfxChannels;
    u32 musicChannels;
} Mixer;
extern Mixer D_030047DC;
extern s32 D_03005DDC, D_03005DD8, D_03005BC4;
extern u8 D_0300530C[];                  /* channels, 0x7C bytes each: music first, then sound effects */
extern void sub_08017640(s32);           /* build the clipping table */
extern void sub_08017F64(u32);           /* set the sound effect channel count */
extern u32 sub_08019374(u32, s32);       /* calls an allocation callback */

/* Sets the number of music channels, moving the sound effect channels and resizing the clipping table to suit. */
void sub_08017388(u32 count) {
    Mixer *mixer = &D_030047DC;
    u32 oldCount = mixer->musicChannels;
    if (count < oldCount) {
        u32 sfxCount = mixer->sfxChannels;
        u32 saved = sfxCount;
        u32 i;
        typedef struct { u32 status; u8 rest[120]; } Channel;
        Channel *unused;
        if (sfxCount != 0) {
            vu32 *dma = (vu32 *)0x040000D4;
            dma[0] = (u32)D_0300530C + oldCount * 0x7C;
            dma[1] = (u32)D_0300530C + count * 0x7C;
            dma[2] = (sfxCount * 0x1F) | 0x84000000;
            dma[2];
        }
        i = count + saved;
        if (i < mixer->totalChannels) {
            Channel *channels = (Channel *)D_0300530C;
            Mixer *loopMixer = &D_030047DC;
            u32 status = 1;
            do {
                channels[i].status = status;
                i++;
            } while (i < D_030047DC.totalChannels);
        }
    } else if (count > oldCount) {
        u32 maxSfx;
        if (count > 0x12) count = 0x12;
        maxSfx = 0x12 - count;
        if (mixer->sfxChannels > maxSfx) sub_08017F64(maxSfx);
    }
    D_030047DC.musicChannels = count;
    D_030047DC.totalChannels = count + D_030047DC.sfxChannels;
    if (count != 0) {
        u32 middle = D_030047DC.clipTableMiddle;
        u32 table = D_030047DC.clipTable;
        u32 bytes = (middle - table) * 2;
        u32 size = 0x200;
        if (count > 2) size = count << 8;
        if (bytes != size) {
            u32 newTable;
            if (table != 0) sub_08019374(table, D_03005DDC);
            newTable = sub_08019374(size, D_03005DD8);
            D_030047DC.clipTable = newTable;
            D_030047DC.clipTableMiddle = newTable + (size >> 1);
        }
        sub_08017640(D_030047DC.clipArg);
    } else {
        D_03005BC4 = count;
    }
}
