#include "common.h"

inline int BackDistance(int offset) { return offset + 1; }

/* Decompresses a RefPack (EA) stream, without its header, into dst; returns the number of bytes read. */
s32 sub_080092FC(u8 *start, s32 unused, u8 *dst)
{
  u8 *src = start;
  u8 *match;
  s32 count;
  u32 code;
  u32 byte1;
  u32 byte2;
  u32 byte3;
  u32 control;
  if (src != NULL)
  {
    while (1)
    {
      code = *src;
      control = code;
      src++;
      if (!(code & 0x80))
      {
        /* 2-byte command: up to 3 literals, then a copy */
        byte1 = *(src++);
        count = code & 3;
        for (count--; count != (-1); count--) *(dst++) = *(src++);
        match = dst - ((((control & 0x60) << 3) + byte1) + 1);
        control &= 0x1C;
        count = (control >> 2) + 2;
        do { if (control || count) *(dst++) = *(match++); else *(dst++) = *(match++); } while ((--count) != (-1));
        continue;
      }
      if (!(code & 0x40))
      {
        /* 3-byte command */
        byte1 = *(src++);
        byte2 = *(src++);
        count = byte1 >> 6;
        for (count--; count != (-1); count--) *(dst++) = *(src++);
        match = dst - BackDistance(((byte1 & 0x3F) << 8) + byte2);
        count = (control & 0x3F) + 3;
        do { *(dst++) = *(match++); } while ((--count) != (-1));
        continue;
      }
      if (!(code & 0x20))
      {
        /* 4-byte command */
        byte1 = *(src++);
        byte2 = *(src++);
        byte3 = *(src++);
        count = code & 3;
        for (count--; count != (-1); count--) *(dst++) = *(src++);
        match = dst - (((((((control & 0x10) << 24) >> 28) << 16) + (byte1 << 8)) + byte2) + 1);
        count = (((control & 0xC) << 6) + byte3) + 4;
        do { *(dst++) = *(match++); } while ((--count) != (-1));
        continue;
      }
      code &= 0x1F;
      if ((u32)(count = code * 4 + 4) <= 0x70)
      {
        /* literal run */
        for (count--; count != (-1); count--) *(dst++) = *(src++);
        continue;
      }
      /* stop command with up to 3 trailing literals */
      count = control & 3;
      for (count--; count != (-1); count--) *(dst++) = *(src++);
      do { code = 0; } while (0);
      break;
    }
  }
  return src - start;
}
