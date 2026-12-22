#include "common.h"

/* Huffman-decodes string number first + skip from a packed string table into out.
 * Table: symbol count, 32 per-length code counts, 32 u16 first codes, symbols, 24-bit string offsets. */
volatile unsigned short sub_08000344(u8 *table, s32 first, s32 skip, u8 *out)
{
  u8 *offsets;
  u8 *symbols;
  int one;
  u8 *src;
  u8 *entry;
  s32 i;
  s32 symbolBase;
  s32 code;
  s32 length;
  s32 temp;
  s32 bit;
  u8 *firstCode;
  u8 *firstCodes;
  bit = 0;
  symbols = table + 0x61;
  offsets = symbols + table[0];
  temp = first * 3;
  entry = offsets + temp;
  temp = skip;
  src = ((table + entry[0]) + (entry[1] << 8)) + (entry[2] << 16);
  i = 0;
  if (i <= temp)
  {
    do
    {
      s32 next = i + 1;
      firstCodes = table + 0x21;
      do
      {
        code = (symbolBase = 0);
        length = 0;
        firstCode = firstCodes;
        {
          s32 limit;
          next_bit:
          code = (code << 1) | (((*src) >> bit) & 1);
          bit++;
          if (bit == 8)
          {
            src++;
            bit = 0;
          }
          limit = firstCode[0] + (firstCode[1] << 8);
          if (code >= limit)
          {
            code = symbols[(code - limit) + symbolBase];
            if (i == skip)
            {
              *(out++) = code;
            }
            if (code || temp)
            {
              goto decoded;
            }
            else
            {
              goto decoded;
            }
          }
          symbolBase += table[(one = 1) + length];
          firstCode += 2;
          length++;
          if (length <= 31)
          {
            goto next_bit;
          }
        }
        decoded:
        ;
      }
      while (code != 0);
      i = next;
    }
    while (i <= skip);
  }
}
