#include "common.h"

struct Mixer
{
  u8 unk0[0x14];
  s32 stereo;
  u8 unk18[4];
  s8 *clipTable;
  u8 unk20[0xc];
  u32 numChannels;
};
extern struct Mixer D_030047DC; /* sound mixer */
extern s32 sub_08019358(s32, s32); /* Div */
/* Builds the mixer's clipping table (256 entries per channel): a ramp from -128 to 127 in the middle, flat on both sides.
   A larger volume (in sixteenths) gives a steeper ramp; 0 picks a default from the channel count. */
void sub_08017640(s32 volume)
{
  struct Mixer *mixer = &D_030047DC;
  u32 size;
  u32 i;
  u32 rampStart;
  u32 rampEnd;
  s32 x;
  s32 off;
  u32 numChannels = mixer->numChannels;
  size = 512;
  if (numChannels > 2)
  {
    size = numChannels << 8;
  }
  if (volume == 0)
  {
    volume = size >> 8;
    if ((&D_030047DC)->stereo)
    {
      volume = volume * 15;
    }
    else
    {
      volume = volume << 3;
    }
  }
  if ((&D_030047DC)->clipTable && size)
  {
    i = sub_08019358(size << 4, volume);
    rampStart = (size - i) >> 1;
    i += rampStart;
    rampEnd = i;
    for (i = 0; i < size; i++)
    {
      if (i < rampStart)
      {
        (&D_030047DC)->clipTable[i] = -128;
      }
      else
      {
        {
          if (i >= rampEnd)
          {
            (&D_030047DC)->clipTable[i] = 127;
          }
          else
          {
            (&D_030047DC)->clipTable[i] = sub_08019358((i - rampStart) << 8, rampEnd - rampStart) - 128;
          }
        }
      }
    }

  }
}
