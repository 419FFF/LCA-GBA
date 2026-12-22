#include "common.h"

struct Sound
{
  s32 done;
  s32 sample;
  u32 priority;
  s32 loopStart;
  s32 volume;
  s32 pan;
  s32 rate;
  u32 unk1C;
};
struct Voice
{
  s32 position;
  s32 start;
  u32 leftVolume;
  s32 unkC;
  s32 step;
  s32 end;
  s32 loopLength;
  u32 rightVolume;
  s32 restart;
  s32 priority;
  struct Sound *sound;
  s32 rate;
  s32 baseVolume;
  s32 pan;
  s32 pad[(0x7C / 4) - 14];
};
struct Mixer
{
  s32 unk0;
  s32 outputRate;
  s32 unk8[3];
  s32 stereo;
  s32 unk18[4];
  s32 voiceCount;
  s32 firstVoice;
};
struct Sample
{
  s32 offset;
  s32 length;
  s32 rate;
};
extern struct Mixer D_030047DC;
extern struct Voice D_0300530C[];
extern struct 
{
  u8 *samples; /* table of struct Sample, offsets relative to it */
  u32 masterVolume;
} D_03005D84;
extern struct Voice *sub_08017478(s32);      /* find a voice for a priority */
extern void sub_080184F4(struct Sound *);    /* stop a sound */
extern s32 sub_08019358(s32, s32);           /* Div */
inline s32 inline_fn(struct Sound *sound)
{
  return sound->pan;
}

/* Starts a sound: reuses the voice already playing it, or takes a free one, and sets up its sample, pitch and volume. */
void sub_08017C3C(struct Sound *sound)
{
  struct Voice *voice;
  s32 sampleIndex;
  s32 voicesLeft;
  s32 start;
  s32 end;
  s32 loopLength;
  s32 loopStart;
  s32 rate;
  if (sound != 0)
  {
    struct Voice *other = &D_0300530C[D_030047DC.firstVoice];
    voicesLeft = D_030047DC.voiceCount;
    if (voicesLeft != 0)
    {
      do
      {
        if (other->sound == sound)
        {
          voice = other;
          goto found;
        }
        voicesLeft--;
        other++;
      }
      while (voicesLeft != 0);
    }
    sound->done = 1;
  }
  voice = 0;
  found:
  if (voice != 0)
  {
    sub_080184F4(sound);
  }
  else
  {
    voice = sub_08017478(sound->priority);
  }

  if (voice != 0)
  {
    struct Sample *sample;
    sampleIndex = sound->sample;
    voice->priority = sound->priority;
    voice->sound = sound;
    start = (s32) D_03005D84.samples;
    sample = (struct Sample *) ((sampleIndex * 12) + ((s32) D_03005D84.samples));
    start += sample->offset;
    voice->start = start;
    voice->restart = start;
    end = start + sample->length;
    voice->end = end;
    voice->unkC = 0;
    loopStart = sound->loopStart;
    if (loopStart >= 0)
    {
      loopLength = (end - start) - loopStart;
    }
    else
    {
      loopLength = 0;
    }
    voice->loopLength = loopLength;
    rate = sound->rate;
    if (rate == 0)
    {
      rate = (((struct Sample *) D_03005D84.samples) + sampleIndex)->rate;
    }
    voice->rate = rate;
    voice->step = sub_08019358(rate << 12, D_030047DC.outputRate) << 4;
    voice->baseVolume = sound->volume;
    voice->pan = inline_fn(sound);
    if (D_030047DC.stereo != 0)
    {
      voice->leftVolume = ((sound->volume * (0x40 - inline_fn(sound))) * D_03005D84.masterVolume) >> 14;
      voice->rightVolume = (D_03005D84.masterVolume * (sound->volume * (inline_fn(sound) + 0x40))) >> 14;
    }
    else
    {
      voice->leftVolume = (sound->volume * D_03005D84.masterVolume) >> 8;
    }
    voice->position = 0;
    sound->done = 0;
  }
}
