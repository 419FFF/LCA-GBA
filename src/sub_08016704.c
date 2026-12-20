#include "common.h"

void sub_08016704(void)
{
  volatile u8 *new_var;
  *((volatile u16 *) 0x04000208) = 0;
  *((volatile u16 *) 0x04000200) &= 0xFF3F;
  *((volatile u16 *) 0x04000208) = 1;
  *((volatile u16 *) 0x04000128) = 0x2003;
  *((volatile u32 *) 0x0400010C) = 0xA4FB;
  *((volatile u16 *) 0x04000202) = 0xC0;
  new_var = (new_var = (volatile u8 *) 0x030044CC);
  *(new_var + 8) = 0;
}
