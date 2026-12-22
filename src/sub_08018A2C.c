#include "common.h"

typedef struct {
  u32 flags; u8 p4[0x20]; s32 note; s32 baseNote; u8 p2C[8]; s32 pitchOffset; s32 volume; u8 p3C[4];
  s32 targetNote; s32 portaSpeed; s32 volumeSlide; u8 pad[0x30];
} SoundChannel;
typedef struct { u8 p0[0xC]; u32 effect; u32 param; } ChannelEffect;
typedef struct { u8 pad[0x2C]; s32 channelCount; } SoundEngine;
typedef struct { u8 pad[0x18]; s32 tick; } MusicPlayer;
extern SoundEngine D_030047DC;
extern SoundChannel D_0300530C[];
extern ChannelEffect D_03005C18[];
extern MusicPlayer D_03005BC4;
extern void sub_08019178(void *);   /* update mixer values */
extern void sub_0801929C(void *);   /* vibrato */
extern void sub_080192C8(void *);   /* tremolo */
extern s32 sub_0801935C(s32, s32);  /* modulo */

/* Applies each sound channel's tracker (MOD-style) effect for this tick, then refreshes its mixer values. */
void sub_08018A2C(void)
{
  s32 n = D_030047DC.channelCount;
  SoundChannel *channel = D_0300530C;
  ChannelEffect *fx = D_03005C18;
  for (; n != 0; n--, channel++, fx++)
  {
    switch (fx->effect)
    {
      case 0: /* arpeggio */
      {
        u32 param = fx->param;
        if (param != 0)
        {
          switch (sub_0801935C(D_03005BC4.tick, 3))
          {
            case 0:
              channel->note = channel->baseNote;
              break;
            case 1:
              channel->note = channel->baseNote + (param >> 4);
              break;
            case 2:
              channel->note = channel->baseNote + (param & 0xF);
              break;
          }
          channel->flags |= 8;
        }
        break;
      }
      case 1: /* portamento up */
        channel->pitchOffset += channel->portaSpeed;
        channel->flags |= 8;
        break;
      case 2: /* portamento down */
        channel->pitchOffset -= channel->portaSpeed;
        channel->flags |= 8;
        break;
      case 5: /* tone portamento + volume slide */
        channel->volume += channel->volumeSlide;
        if (channel->volume < 0)
          channel->volume = 0;
        else if (channel->volume > 0x40)
          channel->volume = 0x40;
        channel->flags |= 0x10;
      case 3: /* tone portamento */
      {
        u32 step = channel->portaSpeed;
        if (step != 0)
        {
          u32 target = channel->targetNote;
          s32 base = channel->baseNote;
          if (target != base)
          {
            s32 cur;
            s32 diff = (target << 7) - ((base << 7) + (cur = channel->pitchOffset));
            s32 sign = diff >> 31;
            if (((diff ^ sign) - sign) > step)
            {
              if (diff > 0)
                channel->pitchOffset = cur + step;
              else
                channel->pitchOffset = cur - step;
            }
            else
            {
              channel->pitchOffset = 0;
              channel->note = target;
              channel->baseNote = target;
            }
            channel->flags |= 8;
          }
        }
        break;
      }
      case 4: /* vibrato */
        sub_0801929C(channel);
        channel->flags |= 8;
        break;
      case 6: /* vibrato + volume slide */
        sub_0801929C(channel);
        channel->volume += channel->volumeSlide;
        if (channel->volume < 0)
          channel->volume = 0;
        else if (channel->volume > 0x40)
          channel->volume = 0x40;
        channel->flags |= 0x18;
        break;
      case 7: /* tremolo */
        sub_080192C8(channel);
        channel->flags |= 0x10;
        break;
      case 10: /* volume slide */
        channel->volume += channel->volumeSlide;
        if (channel->volume < 0)
          channel->volume = 0;
        else if (channel->volume > 0x40)
          channel->volume = 0x40;
        channel->flags |= 0x10;
        break;
    }
    sub_08019178(channel);
  }
}
