#include "common.h"

typedef struct
{
  u32 screenBase;
  u8 pad[0x34 - 4];
} BgLayer;
typedef struct
{
  u8 pad[0x19];
  u8 layer;
  u8 mode;
  u8 pad1B[0x78 - 0x1B];
  BgLayer layers[1];
} GameState;
extern GameState *D_03000A18;   /* game state */
extern u32 D_03003D54;          /* source in the first map buffer */
extern u32 D_03003D58;          /* source in the second map buffer */
extern void sub_08019350(u32, u32, u32);   /* CpuFastSet */
inline u8 *inline_fn(u8 *base, u8 index, int size)
{
  return base + (index * size);
}

/* Copies the visible 28 rows of two 64-tile-wide map buffers to the current layer's two screen bases. */
void sub_080010F8(void)
{
  u32 src1 = D_03003D54;
  GameState *game = D_03000A18;
  u32 dst1 = game->layers[game->layer].screenBase;
  u32 src2 = D_03003D58;
  u8 *secondBases = ((u8 *) game) + 0x7C;
  u32 dst2 = *((u32 *) inline_fn(secondBases, game->layer, 0x34));
  u16 row;
  if (game->mode == 5)
  {
    row = 0;
    do
    {
      sub_08019350(src1, dst1, 0x10);
      sub_08019350(src2, dst2, 0x10);
      sub_08019350(src1 + 0x40, dst1 + 0x800, 4);
      sub_08019350(src2 + 0x40, dst2 + 0x800, 4);
      src1 += 0x80;
      src2 += 0x80;
      dst1 += 0x40;
      dst2 += 0x40;
      row++;
    }
    while (row <= 0x1B);
  }
  else
  {
    vu32 *dma3;
    row = 0;
    dma3 = (vu32 *) 0x040000D4;
    do
    {
      dma3[0] = src1;
      dma3[1] = dst1;
      dma3[2] = 0x84000010;
      dma3[2];
      dma3[0] = src2;
      dma3[1] = dst2;
      dma3[2] = 0x84000010;
      dma3[2];
      dma3[0] = src1 + 0x40;
      dma3[1] = dst1 + 0x800;
      dma3[2] = 0x84000004;
      dma3[2];
      dma3[0] = src2 + 0x40;
      dma3[1] = dst2 + 0x800;
      dma3[2] = 0x84000004;
      dma3[2];
      src1 += 0x80;
      src2 += 0x80;
      dst1 += 0x40;
      dst2 += 0x40;
      row++;
    }
    while (row <= 0x1B);
  }
}
