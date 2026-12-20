#include "common.h"

volatile unsigned short sub_08000344(u8 *tbl, s32 n, s32 last, u8 *out)
{
  u8 *new_var3;
  u8 *syms;
  int new_var4;
  u8 *src;
  u8 *ent;
  s32 i;
  s32 off;
  s32 code;
  s32 k;
  s32 new_var2;
  s32 bit;
  u8 *lim;
  u8 *new_var;
  bit = 0;
  syms = tbl + 0x61;
  new_var3 = syms + tbl[0];
  new_var2 = n * 3;
  ent = new_var3 + new_var2;
  new_var2 = last;
  src = ((tbl + ent[0]) + (ent[1] << 8)) + (ent[2] << 16);
  i = 0;
  if (i <= new_var2)
  {
    do
    {
      s32 next = i + 1;
      new_var = tbl + 0x21;
      do
      {
        code = (off = 0);
        k = 0;
        lim = new_var;
        {
          s32 l;
          next_bit:
          code = (code << 1) | (((*src) >> bit) & 1);
          bit++;
          if (bit == 8)
          {
            src++;
            bit = 0;
          }
          l = lim[0] + (lim[1] << 8);
          if (code >= l)
          {
            code = syms[(code - l) + off];
            if (i == last)
            {
              *(out++) = code;
            }
            if (code || new_var2)
            {
              goto decoded;
            }
            else
            {
              goto decoded;
            }
          }
          off += tbl[(new_var4 = 1) + k];
          lim += 2;
          k++;
          if (k <= 31)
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
    while (i <= last);
  }
}
