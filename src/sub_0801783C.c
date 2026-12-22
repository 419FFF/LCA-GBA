#include "common.h"

typedef struct { u8 numChannels; u8 orderLength; u8 restartOrder; u8 numPatterns; u8 ticksPerRow; u8 tempo; u8 pad[2]; u8 orders[1]; } Song;
typedef struct { u32 flags; u32 numChannels; u8 *orders; s32 orderPos; s32 lastOrder; s32 restartOrder; s32 tick; s32 samplesPerTick; s32 sampleCounter; s32 ticksPerRow; s32 tempo; u8 pad2C[0x48 - 0x2C]; u32 **patterns; u8 pad4C[4]; s32 rowFlagBytes; } Player;
typedef struct { u8 pad[4]; s32 sampleRate; u8 pad8[0x2C - 8]; u32 musicChannels; } Mixer;
typedef struct { u32 status; u8 pad[0x78]; } Channel;
extern Player D_03005BC4;   /* music player */
extern Mixer D_030047DC;    /* sound mixer */
extern Channel D_0300530C[];
extern void sub_08017388(u32);      /* set the music channel count */
extern void sub_080176F0(void);     /* start the sound engine */
extern void sub_08017934(void);     /* stop the music */
extern void sub_08018C7C(s32, u32 *); /* go to the next pattern in the order list, at a given row */
extern s32 sub_08019358(s32, s32);  /* Div */
extern void (*D_03005DDC)(void *);  /* free callback */
extern void *(*D_03005DD8)(u32);    /* alloc callback */
/* Starts playing a music module: sets up the player's timing, builds its table of pattern addresses and starts the sound engine. */
void sub_0801783C(u32 songAddr)
{
  Song *song = (Song *) songAddr;
  u32 i;
  u32 *p;
  u32 n;
  if (D_03005BC4.flags & 3)
    sub_08017934();
  D_03005BC4.tick = 0;
  D_03005BC4.sampleCounter = 0;
  D_03005BC4.tempo = song->tempo;
  D_03005BC4.ticksPerRow = song->ticksPerRow;
  D_03005BC4.numChannels = song->numChannels;
  {
    s32 sampleRate = D_030047DC.sampleRate;
    p = (u32 *)(u32)song->tempo;
    D_03005BC4.samplesPerTick = sub_08019358(sampleRate, sub_08019358((u32)p * 2, 5));
  }
  D_03005BC4.orderPos = -1;
  D_03005BC4.orders = song->orders;
  D_03005BC4.lastOrder = song->orderLength - 1;
  D_03005BC4.restartOrder = song->restartOrder;
  n = song->numChannels;
  D_03005BC4.rowFlagBytes = (s32)(n * 5 + 7) >> 3;
  if (D_03005BC4.patterns != 0)
    D_03005DDC(D_03005BC4.patterns);
  {
    void *(**alloc)(u32) = &D_03005DD8;
    n = song->numPatterns;
    p = (*alloc)(n * 4);
  }
  D_03005BC4.patterns = (u32 **)p;
  /* the patterns follow the order list, word aligned */
  i = ((song->orderLength + 3) >> 2) * 4;
  *(u32 **)p = (u32 *) (D_03005BC4.orders + i);
  i = 1;
  if (i < song->numPatterns) {
    n = (u32)p;
    do {
      p = *(u32 **)n;
      p += *p + 1;
      ((u32 **)n)[1] = p;
      n += 4;
      ++i;
      p = (u32 *)(u32)song->numPatterns;
    } while (i < (u32)p);
  }
  sub_08018C7C(0, p);
  sub_08017388(song->numChannels);
  for (i = 0; i < D_030047DC.musicChannels; i++)
    D_0300530C[i].status = 1;
  sub_080176F0();
  D_03005BC4.flags = 1;
}
