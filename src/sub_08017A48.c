#include "common.h"

struct Fade { s16 step; s16 maxVolume; };
struct Music { u32 flags; u8 pad4[0x18 - 4]; u32 tick; u32 samplesPerTick; u32 samplesLeft; u32 ticksPerRow;
               u8 pad28[0x38 - 0x28]; union { s32 word; struct Fade s; } fade; s32 volume; };
struct Mixer { u8 pad0[0x10]; u32 samplesPerFrame; u8 pad14[0x28 - 0x14]; s32 soundsActive; s32 channelCount; };
struct Channel { u32 flags; u8 pad[0x78]; };
extern struct Music D_03005BC4;
extern struct Mixer D_030047DC;
extern struct Channel D_0300530C[];
extern void sub_080179CC(void);   /* stop the music */
extern void sub_08018864(void);   /* first tick of a row */
extern void sub_08018A2C(void);   /* other ticks */
extern void sub_08018BD4(void);
#define MixSamples ((void (*)(u32))0x03000001)   /* mixer, copied to the start of IWRAM */
/* Per-frame sound update: runs the music's ticks and fade, mixing this frame's samples in between. */
void sub_08017A48(void)
{
  struct Music *fading;
  u32 samples;
  if (D_03005BC4.flags & 4) return;              /* already running */
  D_03005BC4.flags |= 4;
  if ((D_03005BC4.flags & 3) == 1)
  {
    samples = D_030047DC.samplesPerFrame;
    if (samples != 0)
    {
      struct Music *music = &D_03005BC4;
      do
      {
        u32 tick;
        if (music->samplesLeft == 0)
        {
          u32 row_tick;
          sub_08018BD4();
          row_tick = music->tick;
          if (row_tick == 0)
          {
            struct Fade fade = music->fade.s;
            s32 step = music->fade.s.step;
            if (step != 0)
            {
              s32 value = music->volume + step;
              struct Channel *channel = D_0300530C;
              fading = music;
              if ((step > 0) && (value >= fade.maxVolume))
              {
                fading->volume = fade.maxVolume;
                fading->fade.word = row_tick;
                goto updateChannels;
              }
              if (value > 0)
              {
                music->volume = value;
                updateChannels:
                value = D_030047DC.channelCount;
                if (value != 0)
                {
                  do
                  {
                    if (!(channel->flags & 1)) channel->flags |= 0x10;
                    value--;
                    channel++;
                  }
                  while (value != 0);
                }
              }
              else
              {
                goto fadedOut;
              }
            }
            sub_08018864();
          }
          else
          {
            sub_08018A2C();
          }
          D_03005BC4.tick++;
          tick = D_03005BC4.tick;
          if (tick >= D_03005BC4.ticksPerRow) D_03005BC4.tick = 0;
          D_03005BC4.samplesLeft = D_03005BC4.samplesPerTick;
        }
        {
          u32 count = D_03005BC4.samplesLeft;
          if (count > samples) count = samples;
          samples -= count;
          D_03005BC4.samplesLeft -= count;
          MixSamples(count);
        }
      }
      while (samples != 0);
    }
    goto end;
    fadedOut:
    sub_080179CC();
    D_03005BC4.volume = D_03005BC4.fade.s.maxVolume;
    D_03005BC4.fade.word = 0;
  }
  else if (D_030047DC.soundsActive != 0)
  {
    MixSamples(D_030047DC.samplesPerFrame);
  }
  end:
  D_03005BC4.flags &= ~4;
}
