#include "common.h"

struct Oam {
  u32 y:8; u32 affineMode:2; u32 objMode:2; u32 mosaic:1; u32 bpp:1; u32 shape:2;
  u32 x:9; u32 matrixNum:5; u32 size:2;
  u16 tileNum:10; u16 priority:2; u16 paletteNum:4;
  u16 affineParam;
};
struct OamAttr { u32 all; }; /* the first two OAM attributes */
struct Object {
  u8 p0[0xC]; s32 screenX; s32 screenY; u8 p14[0x54]; u32 oamAttr; u8 p6c[0x60]; s32 frameData; u8 pd0[0x40];
  u8 angle; u8 p111; s16 scale; u8 p114[0xE]; u8 priority; u8 p123[5]; u8 palette; u8 p129[0xA];
  u8 affine; u8 p134[4]; u8 flags2;
};
struct DrawEntry { u32 unk; struct Object *obj; };
struct Offset { s32 x; s32 y; };
struct GameState { u8 p0[0x38]; s32 cameraX; s32 cameraY; u8 p40[8]; struct Offset shake; };
struct TileCopy { u32 src; u16 size; };
struct AffineMatrix { u16 pa, pb, pc, pd; };

#define OBJ_FLAG2_SCREEN_SPACE 4
#define OAM_ENTRY_COUNT 128
#define OAM_MATRIX_COUNT 32
#define OBJ_TILE_COUNT 0x400

extern s32 sub_0800ABD0(s32 *);     /* reads a u32 from the stream and advances it */
extern u8 sub_0800AC14(s32 *);      /* reads a u8 */
extern u16 sub_0800AC20(s32 *);     /* reads a u16 */
extern struct GameState *D_03000A18;
extern u16 D_030032B6;              /* OAM entries used */
extern u16 D_03003D1C;              /* affine matrices used */
extern u16 D_03003D22;              /* next free OBJ tile */
extern struct TileCopy *D_030032C4; /* tile data to copy, one per OAM entry */
extern struct AffineMatrix D_030032D4[];
extern s16 D_0801F058[];            /* sine table, 8.8 */
extern s16 D_0801F258[];            /* cosine table, 8.8 */

/* Builds the OAM entries, tile copies and affine matrices for a list of objects from their frame data. */
void sub_08003FBC(struct Oam *oam, struct DrawEntry *list, u16 count)
{
  struct Oam *dst = oam;
  u16 i;
  for (i = 0; i < count; i++)
  {
    struct Object *obj = list[i].obj;
    s32 stream;
    struct OamAttr attr;
    s32 pieces;
    u32 width, height;
    struct Offset shake;
    stream = obj->frameData;
    pieces = sub_0800ABD0(&stream);
    width = sub_0800AC20(&stream);
    height = sub_0800AC20(&stream);
    if (obj->flags2 & OBJ_FLAG2_SCREEN_SPACE)
    {
      shake.x = 0;
      shake.y = 0;
    }
    else
    {
      shake = D_03000A18->shake;
    }
    /* the offset just chosen is then discarded */
    shake.x = 0;
    shake.y = 0;
    while (--pieces != -1)
    {
      attr.all = obj->oamAttr | sub_0800ABD0(&stream);
      if (D_03003D22 > OBJ_TILE_COUNT || D_030032B6 > OAM_ENTRY_COUNT - 1)
        break;
      *dst = *(struct Oam *)&attr;
      dst->x = obj->screenX - D_03000A18->cameraX - shake.x + sub_0800AC14(&stream);
      dst->y = obj->screenY - D_03000A18->cameraY - shake.y + sub_0800AC14(&stream);
      dst->paletteNum = obj->palette;
      dst->priority = obj->priority;
      dst->tileNum = D_03003D22;
      {
        u16 size = sub_0800AC20(&stream);
        D_030032C4[D_030032B6].src = stream;
        D_030032C4[D_030032B6].size = size;
        stream += size;
        D_03003D22 += size >> 5;
      }
      if (obj->affine)
      {
        if (D_03003D1C <= OAM_MATRIX_COUNT - 1)
        {
          u16 cosScaled = (D_0801F258[obj->angle] * obj->scale) >> 8;
          u16 sinScaled = (D_0801F058[obj->angle] * obj->scale) >> 8;
          dst->x -= width >> 1;
          dst->y -= height >> 1;
          /* set matrixNum */
          *(u32 *)dst = (*(u32 *)dst & 0xC1FFFFFF) | (D_03003D1C << 25);
          ((struct AffineMatrix *)(D_03003D1C * 8 + (u32)D_030032D4))->pa = cosScaled;
          D_030032D4[D_03003D1C].pb = sinScaled;
          D_030032D4[D_03003D1C].pc = -sinScaled;
          D_030032D4[D_03003D1C].pd = cosScaled;
          D_03003D1C++;
        }
        else
        {
          attr.all &= ~0x300; /* no matrix left: clear affineMode */
          *dst = *(struct Oam *)&attr;
        }
      }
      dst++;
      D_030032B6++;
    }
  }
}
