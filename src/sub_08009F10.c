#include "common.h"

extern u8 *D_03003E1C[];
extern u16 *D_03003D4C;
extern u16 *D_03003D50;
extern u16 *D_03003D44;
extern u16 *D_03003D48;

static inline u8 Read8(u8 **pp)
{
  u8 v = **pp;
  (*pp)++;
  return v;
}

// Advances the animated background tile rectangles of both layers and writes each current frame into its tilemap.
void sub_08009F10(void)
{
  u8 layer;
  for (layer = 0; layer < 2; layer++)
  {
    u8 *data;
    u16 *timers;
    u16 *tilemap;
    u32 count;
    u8 anim;
    data = D_03003E1C[layer];
    if (data == 0) continue;
    if (layer == 0) { timers = D_03003D4C; tilemap = D_03003D44; }
    else { timers = D_03003D50; tilemap = D_03003D48; }
    if (data == 0) continue;
    count = *((u32 *) data);
    data = data + 4;
    for (anim = 0; anim < count; anim++)
    {
      s32 speed = Read8(&data);
      s32 width = Read8(&data);
      s32 height = Read8(&data);
      s32 frameCount = Read8(&data);
      u16 mapPos = *((u16 *) data);
      u16 tile = *((u16 *) (data + ((timers[anim] >> 8) * 4)));
      s32 y;
      s32 x;
      for (y = 0; y < height; y++)
        for (x = 0; x < width; x++)
        {
          u16 offset = (y << 5) + x;
          tilemap[mapPos + offset] = tile + offset;
        }
      timers[anim] += speed;
      if (timers[anim] >= (frameCount << 8)) timers[anim] = timers[anim] - (frameCount << 8);
      data += frameCount * 4;
    }
  }
}
