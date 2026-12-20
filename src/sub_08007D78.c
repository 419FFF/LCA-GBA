#include "common.h"

extern u8 *D_030032B8;
void sub_080116A4(u32 arg1, u8 arg2);

void sub_08007D78(u8 *a)
{
  // r2 = D_030032B8 + 0xE4 (Arg1)
  u32 arg1 = (u32)D_030032B8 + 0xE4;

  // Calculate the shifted value from a[0] (r0)
  u32 index_val = a[0];
  u32 shifted_value = index_val << 2; // lsls r0, r0, #2

  // Calculate base + 0x78 into r1 first
  u32 temp_r1 = (u32)D_030032B8 + 0x78;

  // Add shifted value to get the final address for Arg2 (r1 = r1 + r0)
  u32 arg2_addr = temp_r1 + shifted_value;

  // Load Arg2: ldrb r1, [r1]
  u8 arg2 = *(u8*)arg2_addr;

  // Call sub_080116A4(Arg1, Arg2)
  sub_080116A4(arg1, arg2);
}
