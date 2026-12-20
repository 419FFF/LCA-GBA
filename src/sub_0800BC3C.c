#include "common.h"

#define F(t,o) (*(t *)((u8 *)p + o))
extern u8 sub_08000DC8();
extern int sub_0800431C(void *, s32, s32);
extern s32 sub_08019488(u16, u8);
extern u32 D_03005ED8;
extern u8 D_03005EDC;
inline s32 inline_fn(s32 arg0)
{
  return arg0 << 8;
}

void sub_0800BC3C(void *p)
{
  s32 new_var3;
  int new_var2;
  u32 old = *((u32 *) (((u8 *) p) + 0x50));
  int new_var;
  if ((*((s32 *) (((u8 *) p) + 0x70))) < ((s32) D_03005EDC))
  {
    if ((*((u8 *) (((u8 *) p) + 0x127))) != 0)
    {
      s32 r;
      sub_0800431C(p, 0xBB, 0x1E);
      r = sub_08019488(*((u16 *) (((u8 *) p) + 0x100)), *((u8 *) (((u8 *) p) + 0x12C)));
      new_var3 = (r << 7) << 1;
      *((s16 *) (((u8 *) p) + 0x102)) = new_var3;
    }
    if ((*((u8 *) (((u8 *) p) + 0x132))) != 0)
    {
      if (sub_08000DC8() <= 0x1F)
      {
        u32 t = *((u32 *) (((u8 *) p) + 0x50));
        if ((t != 3) && (t != 0))
        {
          sub_0800431C(p, 0xBC, 0x1E);
          *((s16 *) (((u8 *) p) + 0x102)) = 0;
          *((u32 *) (((u8 *) p) + 0x50)) = (new_var = 3);
        }
      }
      if ((*((u8 *) (((u8 *) p) + 0x132))) != 0)
      {
        u32 n = D_03005ED8;
        *((u32 *) (((u8 *) p) + 0x50)) = n;
        switch (n)
        {
          case 0:
            if (old != n)
          {
            s32 r;
            sub_0800431C(p, 0xBB, 0x1E);
            r = sub_08019488(*((u16 *) (((u8 *) p) + 0x100)), *((u8 *) (((u8 *) p) + 0x12C)));
            *((s16 *) (((u8 *) p) + 0x102)) = inline_fn(r);
          }
            break;

          case 1:
            if (old != 1)
          {
            s32 r;
            sub_0800431C(p, new_var2 = 0xBD, 0x1E);
            r = sub_08019488(*((u16 *) (((u8 *) p) + 0x100)), *((u8 *) (((u8 *) p) + (0x96 * 2))));
            *((s16 *) (((u8 *) p) + 0x102)) = inline_fn(r);
          }
            break;

          case 2:
            if (old != 2)
          {
            s32 r;
            sub_0800431C(p, 0xBE, 0x1E);
            r = sub_08019488(*((u16 *) (((u8 *) p) + 0x100)), *((u8 *) (((u8 *) p) + (0x96 * 2))));
            *((s16 *) (((u8 *) p) + 0x102)) = inline_fn(r);
          }
            break;

        }

      }
    }
    (*((u16 *) (((u8 *) p) + 0x100)))++;
  }
}
