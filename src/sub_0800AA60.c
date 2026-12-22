#include "common.h"

typedef struct {
  u8 pad0[0x14]; u8 unk14; u8 pad15[0x17C-0x15];
  u8 *archive; u8 *table1; u8 *table3; u8 *table5; u8 *table13; u8 *table9; u8 *table11; u8 *table16; u8 *table18;
  u8 pad1[0x1C0-0x1A0]; u8 *archiveCopy;
} Game;
extern Game *D_03000A18;
extern s32 D_03003D98[20];   /* copy of the archive's header */
extern u8 *D_03004078;       /* the archive table at header word 7 */
static inline s32 ReadWord(s32 **cursor)
{
  s32 word = **cursor;
  (*cursor)++;
  return word;
}
/* Opens the asset archive: copies its 20-word header and turns the table offsets in it into pointers. */
void sub_0800AA60(s32 *data)
{
  Game *game = D_03000A18;
  u8 *base;
  game->archive = base = (u8 *)data;
  game->archiveCopy = (u8 *)data;
  D_03003D98[0] = ReadWord(&data);
  D_03003D98[1] = ReadWord(&data);
  D_03003D98[2] = ReadWord(&data);
  D_03003D98[3] = ReadWord(&data);
  D_03003D98[4] = ReadWord(&data);
  D_03003D98[5] = ReadWord(&data);
  D_03003D98[6] = ReadWord(&data);
  D_03003D98[7] = ReadWord(&data);
  D_03003D98[8] = ReadWord(&data);
  D_03003D98[9] = ReadWord(&data);
  D_03003D98[10] = ReadWord(&data);
  D_03003D98[11] = ReadWord(&data);
  D_03003D98[12] = ReadWord(&data);
  D_03003D98[13] = ReadWord(&data);
  D_03003D98[14] = ReadWord(&data);
  D_03003D98[15] = ReadWord(&data);
  D_03003D98[16] = ReadWord(&data);
  D_03003D98[17] = ReadWord(&data);
  D_03003D98[18] = ReadWord(&data);
  D_03003D98[19] = ReadWord(&data);
  game->table1 = base + D_03003D98[1];
  game->table3 = game->archive + D_03003D98[3];
  game->table5 = game->archive + D_03003D98[5];
  D_03004078 = game->archive + D_03003D98[7];
  game->table9 = game->archive + D_03003D98[9];
  game->table11 = game->archive + D_03003D98[11];
  game->table13 = game->archive + D_03003D98[13];
  game->table16 = game->archive + D_03003D98[16];
  game->table18 = game->archive + D_03003D98[18];
  game->unk14 = D_03003D98[15];
}
