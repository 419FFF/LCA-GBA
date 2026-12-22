#include "common.h"

typedef struct { u8 pad[0x14]; u8 unk14; } S20;
typedef struct {
    u32 flags; u32 unk4; u8 pad8[0xC]; u32 unk14; u32 unk18; u32 unk1C; S20 *unk20; u8 pad24[0xC];
    s32 unk30; s32 unk34; s32 unk38; s32 unk3C; s32 unk40; s32 unk44; s32 unk48; s32 unk4C; s32 unk50;
    u8 pad54[8]; s32 unk5C; u8 pad60[0xC]; s32 unk6C; u8 pad70[0xC];
} Chan;
typedef struct { u32 unk0; u32 unk4; u32 unk8; u32 unkC; u32 unk10; } Note;
typedef struct {
    u32 unk0; u32 unk4; u8 *unk8; u32 unkC; u32 unk10; u32 unk14; u32 unk18; u32 unk1C; u32 unk20;
    u32 unk24; u32 unk28; u32 unk2C; u32 unk30; u32 unk34; u32 unk38; u32 unk3C; u32 unk40; u32 unk44;
    u32 *unk48; u32 *unk4C; u8 pad50[0x16C]; void (*unk1BC)(u32, u32);
} Player;
typedef struct { u32 unk0; u32 unk4; u8 pad[0x24]; u32 unk2C; } Info;
extern Player D_03005BC4;
extern Info D_030047DC;
extern Chan D_0300530C[];
extern u32 sub_08019358(u32, u32);

static inline void Restart(u32 v)
{
    Chan *c = D_0300530C;
    u32 n;
    D_03005BC4.unk38 = 0;
    D_03005BC4.unk3C = v;
    for (n = D_030047DC.unk2C; n != 0; n--, c++) {
        if (!(c->flags & 1))
            c->flags |= 0x10;
    }
}

// Applies one effect command from a note to its channel. Commands are keyed
// by b->unkC; most write a channel field, some update the global player state.
void sub_08018E70(Chan *chan, Note *note)
{
    u32 v;

    switch (note->unkC) {
    case 1:
    case 2:
    case 3:
        v = note->unk10;
        if (v)
            chan->unk44 = v * 8;
        break;
    case 4:
        v = note->unk10;
        if (v) {
            u32 hi = v >> 4;
            u32 lo = v & 0xF;
            if (hi)
                chan->unk4C = hi;
            if (lo)
                chan->unk50 = lo;
        }
        break;
    case 5:
    case 6:
    case 10:
        v = note->unk10;
        if (v) {
            if (v <= 0xF)
                chan->unk48 = -v;
            else
                chan->unk48 = v >> 4;
        }
        break;
    case 9:
        if (note->unk4) {
            v = note->unk10;
            if (v) {
                chan->unk4 += v << 8;
                while (chan->unk4 > chan->unk14)
                    chan->unk4 -= chan->unk18;
            }
        }
        break;
    case 8:
        chan->unk3C = (note->unk10 >> 1) - 0x40;
        chan->flags |= 0x10;
        break;
    case 11:
        D_03005BC4.unkC = note->unk10 - 1;
        D_03005BC4.unk30 = *D_03005BC4.unk4C;
        break;
    case 12:
        chan->unk38 = note->unk10;
        chan->flags |= 0x10;
        break;
    case 13:
        v = note->unk10;
        {
            u32 hi = v >> 4;
            u32 lo = v & 0xF;
            u32 n = hi * 10 + lo;
            D_03005BC4.unkC++;
            if (D_03005BC4.unkC > D_03005BC4.unk10)
                D_03005BC4.unkC = D_03005BC4.unk14;
            D_03005BC4.unk30 = n;
            D_03005BC4.unk2C = D_03005BC4.unk8[D_03005BC4.unkC];
            D_03005BC4.unk4C = (u32 *)D_03005BC4.unk48[D_03005BC4.unk2C];
        }
        break;
    case 14:
        v = note->unk10;
        switch (v >> 4) {
        case 5:
            chan->unk30 = v & 0xF;
            break;
        case 10:
            chan->unk38 += v & 0xF;
            if (chan->unk38 > 0x40)
                chan->unk38 = 0x40;
            chan->flags |= 0x10;
            break;
        case 11:
            chan->unk38 -= v & 0xF;
            if (chan->unk38 < 0)
                chan->unk38 = 0;
            chan->flags |= 0x10;
            break;
        case 14:
            D_03005BC4.unk34 = v;
            break;
        case 1:
        default:
            if (D_03005BC4.unk1BC)
                D_03005BC4.unk1BC(note->unkC, v);
            break;
        }
        break;
    case 15:
        v = note->unk10;
        if (v <= 0xF) {
            D_03005BC4.unk24 = v;
        } else {
            D_03005BC4.unk28 = v;
            D_03005BC4.unk1C = sub_08019358(D_030047DC.unk4, sub_08019358(v << 1, 5));
        }
        break;
    case 16:
        Restart(note->unk10);
        break;
    case 17:
        v = note->unk10;
        {
            s32 x = v >> 4;
            if (v <= 0xF)
                x = -v;
            D_03005BC4.unk3C += x;
            if (D_03005BC4.unk3C > 0x100) {
                if (x >= 0)
                    D_03005BC4.unk3C = 0x100;
                else
                    D_03005BC4.unk3C = 0;
            }
        }
        break;
    case 20:
        if (chan->unk20->unk14)
            chan->flags |= 4;
        else
            chan->flags = 1;
        break;
    case 21:
        chan->unk5C = chan->unk6C = note->unk10;
        break;
    case 31:
    default:
        if (D_03005BC4.unk1BC)
            D_03005BC4.unk1BC(note->unkC, note->unk10);
        break;
    }
}
