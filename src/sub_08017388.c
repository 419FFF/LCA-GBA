#include "common.h"

typedef struct {
    u32 pad0[2];
    u32 unk8;
    u32 padC[3];
    s32 unk18;
    u32 unk1C;
    s32 unk20;
    u32 pad24;
    u32 unk28;
    u32 unk2C;
} St;
extern St D_030047DC;
extern s32 D_03005DDC, D_03005DD8, D_03005BC4;
extern u8 D_0300530C[];
extern void sub_08017640(s32);
extern void sub_08017F64(u32);
extern u32 sub_08019374(u32, s32);

void sub_08017388(u32 n) {
    St *state = &D_030047DC;
    u32 old = state->unk2C;
    if (n < old) {
        u32 cnt = state->unk28;
        u32 saved = cnt;
        u32 i;
        typedef struct { u32 status; u8 rest[120]; } Entry;
        Entry *p;
        if (cnt != 0) {
            vu32 *dma = (vu32 *)0x040000D4;
            dma[0] = (u32)D_0300530C + old * 0x7C;
            dma[1] = (u32)D_0300530C + n * 0x7C;
            dma[2] = (cnt * 0x1F) | 0x84000000;
            dma[2];
        }
        i = n + saved;
        if (i < state->unk8) {
            Entry *entries = (Entry *)D_0300530C;
            St *loopState = &D_030047DC;
            u32 status = 1;
            do {
                entries[i].status = status;
                i++;
            } while (i < D_030047DC.unk8);
        }
    } else if (n > old) {
        u32 r;
        if (n > 0x12) n = 0x12;
        r = 0x12 - n;
        if (state->unk28 > r) sub_08017F64(r);
    }
    D_030047DC.unk2C = n;
    D_030047DC.unk8 = n + D_030047DC.unk28;
    if (n != 0) {
        u32 end = D_030047DC.unk18;
        u32 b = D_030047DC.unk1C;
        u32 bytes = (end - b) * 2;
        u32 sz = 0x200;
        if (n > 2) sz = n << 8;
        if (bytes != sz) {
            u32 r;
            if (b != 0) sub_08019374(b, D_03005DDC);
            r = sub_08019374(sz, D_03005DD8);
            D_030047DC.unk1C = r;
            D_030047DC.unk18 = r + (sz >> 1);
        }
        sub_08017640(D_030047DC.unk20);
    } else {
        D_03005BC4 = n;
    }
}
