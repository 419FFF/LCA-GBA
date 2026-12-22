#include "common.h"

typedef struct 
{
  u8 pad[0x14];
  u16 lost;           /* set once the link has been failing too long */
  u16 pad2;
  vu16 noKeyRecord;   /* when nonzero, the key globals are not updated */
  vu16 status;        /* result of this frame's link exchange */
  u16 pad3;
  u16 f1E;
  vu16 f20;
} LinkState;
extern LinkState D_030045DC;
extern vu16 D_04000130;    /* REG_KEYINPUT */
extern vu16 D_03006550;    /* keys held */
extern vu16 D_03006552;    /* keys newly pressed */
extern vu16 D_03004624;    /* recorded held keys */
extern vu16 D_0300462C;    /* recorded new keys */
extern vu16 D_030047DA;    /* players that answered (bit mask) */
extern vu16 D_030047D6;    /* previous status */
extern vu16 D_030047D4;    /* stall count */
extern u16 D_030045D4;     /* players expected (bit mask) */
extern vu8 D_030046C8;     /* frame counter, wraps every 256 frames */
extern vu8 D_030044CC;
extern vu16 D_030046CA;    /* errors in the last 256 frames */
extern vu16 D_030046CC;    /* errors in the current 256 frames */
extern vu16 D_030046CE;    /* recovery already tried in this window */
extern u16 D_030046D0;     /* link is persistently bad */
extern vu16 D_030046D2;    /* consecutive stalled frames */
extern vu16 D_030045CC;    /* frames spent with stalls counted */
extern u16 sub_080168D0(s32);   /* exchange data over the link */
extern void sub_08016704(void);
extern void sub_0801637C(void);
extern void sub_080166EC(void);

#define KEYS_MASK 0x3FF
#define KEYS_LR 0x300

/* Per-frame link cable update: reads the keys, runs the exchange and watches for errors and stalls. */
u16 sub_08016E38(s32 mode)
{
  u16 keys;
  int newKeys;
  int count;
  keys = KEYS_MASK ^ D_04000130;
  keys = keys & (0xFFFF & ~KEYS_LR);
  D_03006552 = (newKeys = keys & (~D_03006550));
  D_03006550 = keys;
  if (D_030045DC.noKeyRecord == 0)
  {
    D_03004624;
    D_03004624 = keys;
    D_0300462C;
    D_0300462C = newKeys;
  }
  D_030047DA = 0;
  D_030047D6 = D_030045DC.status;
  D_030045DC.status = 0;
  D_030045DC.status = sub_080168D0(mode);
  D_030045DC.status = D_030045DC.status | D_030047D4;
  D_030047D4 = 0;
  if ((D_030047DA & D_030045D4) != D_030045D4)
  {
    D_030045DC.status = 1;
  }
  D_030046C8++;
  if (D_030046C8 == 0)
  {
    D_030046CA = D_030046CC;
    D_030046CC = 0;
    D_030046CE = 0;
  }
  if (D_030045DC.status != 0 && mode == 1)
  {
    count = D_030046CC + 1;
    D_030046CC = count;
    if ((u16)count > 100)
    {
      if (D_030046CE == 0)
      {
        sub_08016704();
        sub_0801637C();
        if (D_030045DC.noKeyRecord == 0)
        {
          D_030044CC = 8;
        }
        sub_080166EC();
        D_030046CE = mode;
        D_030046C8 = 0;
        D_030045DC.f1E = mode;
      }
      else if (D_030046CA > 100)
      {
        D_030046D0 = mode;
      }
    }
  }
  if ((D_030045DC.status != 0 && D_030047D6 != 0) || D_030046D0 != 0)
  {
    count = D_030046D2 + 1;
    D_030046D2 = count;
    if ((u16)count > 120)
    {
      D_030047D4++;
    }
  }
  else if (D_030046D2 != 0)
  {
    D_030046D2 = D_030046D0;
  }
  if (D_030047D4 != 0)
  {
    count = D_030045CC + 1;
    D_030045CC = count;
    if ((u16)count > 120)
    {
      D_030045DC.lost = 1;
    }
  }
  D_030045DC.f20 = 0;
  return D_030045DC.status;
}
