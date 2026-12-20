#include "common.h"

extern void sub_08017318(void);
extern void sub_0801637C(void);
extern void sub_08019354(void *, void *, u32);
extern volatile u16 D_030045D4;
extern volatile u16 D_030045D6;
extern volatile u16 D_030047D4;
extern volatile u16 D_030045D8;
extern volatile u16 D_030047D6;
extern volatile u16 D_030047D8;
extern volatile u16 D_030047DA;
extern volatile u32 D_030045DC;
extern volatile u32 D_030045D0;
extern volatile u32 D_030046C0;
extern volatile u16 D_03006554;
void sub_08017294(void)
{
  u16 zero;
  u16 *new_var;
  sub_08017318();
  sub_0801637C();
  D_030045D4 = 0;
  D_030045D6 = 0;
  D_030047D4 = 0;
  new_var = &zero;
  D_030045D8 = 0;
  D_030047D6 = 0;
  D_030047D8 = 0;
  D_030047DA = 0;
  zero = 0;
  sub_08019354(new_var, (void *) (&D_030045DC), 0x01000014);
  D_030045D0 = 0;
  D_030046C0 = 0;
  D_030045DC = 1;
  D_03006554 = 1;
}
