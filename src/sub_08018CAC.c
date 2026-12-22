#include "common.h"

/* XM-style instrument with its single sample; the sample data follows the header. */
typedef struct {
    u32 length; u32 loopStart; u32 loopLength;  /* loopLength 0 = no loop */
    u8 volume; u8 panning; s8 finetune; s8 relativeNote;
    u8 unk10[0x6C]; u8 data[1];
} Instrument;
typedef struct {
    u32 flags; u8 *samplePos; u32 unk8; u32 sampleFraction; u32 unk10; s32 sampleEnd; s32 loopLength;
    u32 unk1C; Instrument *instrument;
    u32 unk24; s32 unk28; s32 relativeNote; s32 finetune; u32 unk34; s32 volume; s32 pan;
    u8 unk40[0x18]; u32 fadeoutVolume; u32 volumeEnvelopeTick; u32 unk60; u32 unk64; u32 envelopeVolume;
    u32 panEnvelopeTick; u32 unk70; u32 unk74; u32 envelopePan;
} Channel;
typedef struct { u8 unk0[0x44]; Instrument **instruments; } Player;
typedef struct { u32 note; u32 instrument; u32 volumeColumn; u32 effect; } Cell;
extern Player D_03005BC4;

/* Applies the note and instrument fields of a song cell to a channel. */
void sub_08018CAC(Channel *chan, Cell *cell) {
    s32 instrumentNum = cell->instrument;
    u32 effect = cell->effect;
    u32 note = cell->note;
    if (instrumentNum != 0) {
        Instrument *inst;
        u8 *sample;
        u32 t;
        inst = chan->instrument = D_03005BC4.instruments[instrumentNum - 1];
        sample = inst->data;
        chan->volume = inst->volume;
        t = inst->panning;
        chan->pan = (t >> 1) - MUSIC_PAN_MAX;
        chan->flags |= MUSIC_CHANNEL_MIX_DIRTY;
        t = inst->loopLength;
        chan->sampleEnd = (s32)(sample + (t != 0 ? inst->loopStart + t : inst->length));
        chan->loopLength = inst->loopLength;
        chan->relativeNote = inst->relativeNote;
        if (note != 0) {
            /* effects 3 and 5 are tone portamento: the sample keeps playing */
            if (effect != 3 && effect != 5) {
                chan->samplePos = sample;
                chan->sampleFraction = 0;
                chan->finetune = inst->finetune;
            }
        } else {
            chan->fadeoutVolume = 0xFFFF;
            chan->volumeEnvelopeTick = note;
            chan->envelopeVolume = MUSIC_VOLUME_MAX;
            chan->unk60 = note;
            chan->unk64 = note;
            chan->panEnvelopeTick = note;
            chan->envelopePan = 32;
            chan->unk70 = note;
            chan->unk74 = note;
        }
    } else if (note != 0 && note != 97 /* key off */ && effect == 0) {
        chan->samplePos = chan->instrument->data;
        chan->sampleFraction = effect;
    }
}
