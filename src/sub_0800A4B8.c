#include "common.h"

struct LevelHeader { u32 blockCount; u32 b; u32 c; u32 layerCount; u32 e; u32 f; u8 g; u8 h; u8 i; u8 j; };
struct GameState {
  u8 p0[0xC]; u32 flags; u8 p10[0x11]; u8 layerCount; u8 p22[0x14]; u16 f36; u8 p38[0x130];
  u32 objPalette; u32 f16C; u8 p170[0xC]; u8 *assetBase; u8 p180[0x10];
  u32 *levelOffsets; u32 *tilesetOffsets; u32 *animOffsets; u8 p19c[0x1C]; u32 f1B8;
};
struct Tileset { u32 tileCount; u8 pad[0x200]; };
struct W { u8 p0[0x180]; u32 f180; };

#define BG_PALETTE_ADDR 0x05000000
#define OBJ_PALETTE_ADDR 0x05000200
#define VRAM_ADDR 0x06000000
#define TILE_BYTES 32
#define LAYER_COUNT 2
#define NO_ANIM 0xFF

extern struct GameState *D_03000A18;
extern u8 *D_03003D3C;          /* current level data */
extern struct LevelHeader D_03003DF8;
extern u8 *D_03003DE8[];        /* map data of each layer */
extern u32 D_03003E14;          /* bytes of tiles loaded into VRAM */
extern u8 *D_03003E18;          /* tileset being loaded */
extern u8 *D_03003E1C[];        /* tile animation of each layer */
extern u8 *D_03003D40;          /* decompression buffer */
extern u16 *D_03003D44, *D_03003D48, *D_03003D4C, *D_03003D50;
extern struct W *D_030001C4;
extern u8 D_080311B8[];
extern void sub_080016E0(void);
extern void sub_080092FC(void *, s32, void *);      /* decompresses */
extern void sub_0800A23C(void *);                   /* loads the objects */
extern void sub_08019350(void *, void *, u32);      /* copies words */
extern void sub_08000DFC(u32, void *);

#define ASSET(table, index) (D_03000A18->assetBase + D_03000A18->table[index])
#define READ8(dst) { u8 v = *src; src++; dst = v; }
#define READ32(dst) { u32 v = *(u32 *)src; src += 4; dst = v; }

static inline void LoadTileset(u8 layer, u8 id)
{
  struct Tileset tileset;
  u8 *data;
  u32 *p;
  data = ASSET(tilesetOffsets, id);
  D_03003E18 = data;
  p = (u32 *)data;
  tileset.tileCount = *p++;
  if (layer <= LAYER_COUNT - 1)
  {
    sub_08019350(p, (void *)BG_PALETTE_ADDR, 0x80);
    *(u16 *)BG_PALETTE_ADDR = 0;
    sub_080092FC(data + 0x204, 0, D_03003D40);
    sub_08019350(D_03003D40, (void *)(D_03003E14 + VRAM_ADDR), (tileset.tileCount * TILE_BYTES / 4) & 0x1FFFFF);
    D_03003E14 += tileset.tileCount * TILE_BYTES;
  }
}
static inline void LoadTileAnim(u8 layer, u8 id)
{
  u8 *data = ASSET(animOffsets, id);
  if (layer <= LAYER_COUNT - 1)
  {
    D_03003E1C[layer] = 0;
    if (id != NO_ANIM)
      D_03003E1C[layer] = data;
  }
}
static inline u8 Read8(u8 **p)
{
  u8 v = **p;
  (*p)++;
  return v;
}
/* Loads a level: its header, tilesets, map layers and objects. */
void sub_0800A4B8(u8 level)
{
  u8 *lastBlock;
  u16 i;
  u8 *src;
  s32 k;
  struct GameState *game;
  src = ASSET(levelOffsets, level);
  lastBlock = 0;
  sub_080016E0();
  D_03003D3C = src;
  READ32(D_03003DF8.blockCount);
  READ32(D_03003DF8.b);
  READ32(D_03003DF8.c);
  READ32(D_03003DF8.layerCount);
  READ32(D_03003DF8.e);
  READ32(D_03003DF8.f);
  READ8(D_03003DF8.g);
  READ8(D_03003DF8.h);
  READ8(D_03003DF8.i);
  READ8(D_03003DF8.j);
  for (i = 0; i < D_03003DF8.blockCount; i++)
  {
    u32 size = *(u32 *)src;
    src += 4;
    lastBlock = src;
    src += size;
  }
  for (i = 0; i < D_03003DF8.layerCount; i++)
  {
    u8 tilesetId;
    u8 animId;
    u32 size;
    tilesetId = Read8(&src);
    animId = Read8(&src);
    src += 2;
    READ32(size);
    if (i <= LAYER_COUNT - 1)
      D_03003DE8[i] = src;
    src += size;
    LoadTileset(i, tilesetId);
    LoadTileAnim(i, animId);
  }
  D_03000A18->layerCount = D_03003DF8.layerCount;
  sub_080092FC(lastBlock, 0, D_03003D40);
  game = D_03000A18;
  if (!(game->flags & 0x40))
  {
    D_030001C4->f180 = 0;
    game->f1B8 = 0;
    sub_0800A23C(src);
  }
  /* the object loader left objPalette pointing just past the object records */
  sub_08019350((void *)D_03000A18->objPalette, (void *)OBJ_PALETTE_ADDR, 0x80);
  for (k = 0; k < 0x400; k++)
    D_03003D44[k] = D_03003D48[k] = k;
  for (k = 0; k < 0x100; k++)
    D_03003D4C[k] = D_03003D50[k] = 0;
  sub_08000DFC(D_03000A18->f16C, D_080311B8);
  D_03000A18->f36 = 0;
}
