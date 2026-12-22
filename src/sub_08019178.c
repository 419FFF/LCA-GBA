#include "common.h"

struct Channel { u32 flags; u8 p0[4]; u32 volLeft; u8 p1[4]; s32 step; u8 p2[8]; u32 volRight; u8 p3[4]; s32 note; u8 p4[4]; s32 basePitch; s32 pitchBend; s32 pitchOffset; u32 volume; s32 pan; u8 p5[0x18]; u32 envelope; u8 p6[0xC]; u32 sampleVolume; u8 p7[0xC]; s32 panSpread; };
struct MixerSettings { u8 p[4]; s32 rate; u8 q[0xC]; s32 stereo; };
struct MasterSettings { u8 p[0x3C]; u32 volume; };
extern struct MixerSettings D_030047DC;
extern struct MasterSettings D_03005BC4;
extern u16 D_08033E4C[];
extern u32 D_0803924C[];
extern s32 sub_08019358(s32, s32);
// Recomputes a sound channel's playback step and left/right volumes when their dirty flags are set.
void sub_08019178(struct Channel *chan)
{
  u32 volume;
  u32 sampleVolume;
  u32 flags = chan->flags;
  if (flags & 1)
    return;
  if (flags & 8)
  {
    u32 freq;
    volume = ((chan->basePitch + chan->note) << 7) + chan->pitchBend + chan->pitchOffset;
    if (volume <= 0x29FF)
      freq = D_08033E4C[volume];
    else
      freq = D_0803924C[volume - 0x2A00];
    chan->step = sub_08019358(freq << 12, D_030047DC.rate) * 16;
  }
  if (flags & 0x10)
  {
    sampleVolume = chan->sampleVolume;
    volume = (chan->volume * D_03005BC4.volume) >> 8;
    if (D_030047DC.stereo != 0)
    {
      s32 pan = chan->pan;
      s32 spread = chan->panSpread - 0x20;
      pan += (u32)((pan > 0x3F ? 0x80 - pan : pan + 0x80) * spread) >> 5;
      if (pan < -0x40)
        pan = -0x40;
      else if (pan > 0x40)
      {
        if (flags || volume)
          pan = 0x40;
        else
          pan = 0x40;
      }
      if (flags & 4)
      {
        u32 envelope = chan->envelope >> 4;
        chan->volLeft = ((0x40 - pan) * volume * sampleVolume * envelope) >> 24;
        chan->volRight = ((pan + 0x40) * volume * sampleVolume * envelope) >> 24;
      }
      else
      {
        chan->volLeft = ((0x40 - pan) * volume * sampleVolume) >> 12;
        chan->volRight = ((pan + 0x40) * volume * sampleVolume) >> 12;
      }
    }
    else if (flags & 4)
      chan->volLeft = (volume * sampleVolume * chan->envelope) >> 22;
    else
      chan->volLeft = (volume * sampleVolume) >> 6;
  }
  chan->flags = flags & ~0x18;
}
