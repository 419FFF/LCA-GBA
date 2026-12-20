#include "common.h"

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
M2C_UNK sub_0800AC14(s32 *);
s16 sub_0800AC20(s32 *);
inline s32 *inline_fn(s8 *arg0, unsigned long arg1)
{
  return (s32 *) (arg0 + arg1);
}

inline s8 *inline_fn2(void *arg0)
{
  return (s8 *) (*((void **) (((s8 *) arg0) + 0x184)));
}

inline void *inline_fn23(void *arg0)
{
  return *((void **) (((s8 *) arg0) + 0x184));
}

void sub_08010184(void)
{
  s32 sp0;
  s32 sp4;
  s32 sp8;
  s32 spC;
  s32 sp10;
  s32 sp14;
  s32 sp18;
  void *temp_r0;
  void *temp_r0_2;
  void *temp_r0_4;
  void *temp_r0_5;
  void *temp_r0_6;
  void *temp_r0_7;
  temp_r0 = *((void **) 0x03000A18);
  sp0 = (*inline_fn((s8 *) temp_r0, 0x17C)) + (*inline_fn((s8 *) inline_fn23(temp_r0), 0x354));
  sub_0800AC14(&sp0);
  sub_0800AC14(&sp0);
  sub_0800AC20(&sp0);
  *((s16 *) 0x03004020) = sub_0800AC20(&sp0);
  temp_r0_2 = *((void **) 0x03000A18);
  sp4 = (*inline_fn((s8 *) temp_r0_2, 0x17C)) + (*inline_fn((s8 *) inline_fn23(temp_r0_2), 0x358));
  sub_0800AC14(&sp4);
  sub_0800AC14(&sp4);
  sub_0800AC20(&sp4);
  *((s16 *) 0x03004022) = sub_0800AC20(&sp4);
  temp_r0_6 = *((void **) 0x03000A18);
  sp8 = (*inline_fn((s8 *) temp_r0_6, 0x17C)) + (*inline_fn((s8 *) inline_fn23(temp_r0_6), 0x35C));
  sub_0800AC14(&sp8);
  sub_0800AC14(&sp8);
  sub_0800AC20(&sp8);
  *((s16 *) 0x03004024) = sub_0800AC20(&sp8);
  temp_r0_4 = *((void **) 0x03000A18);
  spC = (*inline_fn((s8 *) temp_r0_4, 0x17C)) + (*inline_fn((s8 *) inline_fn23(temp_r0_4), 0x360));
  sub_0800AC14(&spC);
  sub_0800AC14(&spC);
  sub_0800AC20(&spC);
  *((s16 *) 0x03004026) = sub_0800AC20(&spC);
  temp_r0_5 = *((void **) 0x03000A18);
  sp10 = (*inline_fn((s8 *) temp_r0_5, 0x17C)) + (*inline_fn((s8 *) inline_fn23(temp_r0_5), 0x364));
  sub_0800AC14(&sp10);
  sub_0800AC14(&sp10);
  sub_0800AC20(&sp10);
  *((s16 *) 0x03004028) = sub_0800AC20(&sp10);
  temp_r0_6 = *((void **) 0x03000A18);
  sp14 = (*inline_fn((s8 *) temp_r0_6, 0x17C)) + (*inline_fn((s8 *) inline_fn23(temp_r0_6), 0x368));
  sub_0800AC14(&sp14);
  sub_0800AC14(&sp14);
  sub_0800AC20(&sp14);
  *((s16 *) 0x0300402A) = sub_0800AC20(&sp14);
  temp_r0_7 = *((void **) 0x03000A18);
  sp18 = (*inline_fn((s8 *) temp_r0_7, 0x17C)) + (*inline_fn(inline_fn2(temp_r0_7), 0x3B4));
  sub_0800AC14(&sp18);
  sub_0800AC14(&sp18);
  sub_0800AC20(&sp18);
  *((s16 *) 0x0300402C) = sub_0800AC20(&sp18);
}
