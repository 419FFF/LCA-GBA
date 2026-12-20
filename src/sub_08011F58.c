#include "common.h"

typedef struct { u8 pad[0x12C]; s8 mode; u8 pad2[0x4B]; u8 *tbl; } St;
extern St *D_03000A18;
u32 sub_08011F58(u16 c)
{
  u16 v = c;
  u32 flag = 0;
  if (v == 0x20) v = 0x40;
  v -= 0x20;
  if (v == 0x10) v = 0x2F;
  if (v == 0xDF) v = 0x3F;
  if (v == 9) { v = 8; flag = 1; }
  if (D_03000A18->mode == 3 || D_03000A18->mode == 1) {
    if (v == 0x81) v = 0x0A;
    else if (v == 0x9F) v = 0x0B;
    else if (v == 0xBF) v = 9;
  }
  if ((u32)((v - 0xA0) << 16) <= 0x035F0000)
    v = D_03000A18->tbl[v - 0xA0] | (flag << 10);
  return v | 0xE000;
}
