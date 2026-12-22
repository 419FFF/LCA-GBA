#include "common.h"

typedef struct {
  u8 pad0[0x14]; u8 f14; u8 pad15[0x17C-0x15];
  u8 *f17C; u8 *f180; u8 *f184; u8 *f188; u8 *f18C; u8 *f190; u8 *f194; u8 *f198; u8 *f19C;
  u8 pad1[0x1C0-0x1A0]; u8 *f1C0;
} O;
extern O *D_03000A18;
extern s32 D_03003D98[20];
extern u8 *D_03004078;
static inline s32 Read(s32 **p)
{
  s32 v = **p;
  (*p)++;
  return v;
}
void sub_0800AA60(s32 *s)
{
  O *o = D_03000A18;
  u8 *base;
  o->f17C = base = (u8 *)s;
  o->f1C0 = (u8 *)s;
  D_03003D98[0] = Read(&s);
  D_03003D98[1] = Read(&s);
  D_03003D98[2] = Read(&s);
  D_03003D98[3] = Read(&s);
  D_03003D98[4] = Read(&s);
  D_03003D98[5] = Read(&s);
  D_03003D98[6] = Read(&s);
  D_03003D98[7] = Read(&s);
  D_03003D98[8] = Read(&s);
  D_03003D98[9] = Read(&s);
  D_03003D98[10] = Read(&s);
  D_03003D98[11] = Read(&s);
  D_03003D98[12] = Read(&s);
  D_03003D98[13] = Read(&s);
  D_03003D98[14] = Read(&s);
  D_03003D98[15] = Read(&s);
  D_03003D98[16] = Read(&s);
  D_03003D98[17] = Read(&s);
  D_03003D98[18] = Read(&s);
  D_03003D98[19] = Read(&s);
  o->f180 = base + D_03003D98[1];
  o->f184 = o->f17C + D_03003D98[3];
  o->f188 = o->f17C + D_03003D98[5];
  D_03004078 = o->f17C + D_03003D98[7];
  o->f190 = o->f17C + D_03003D98[9];
  o->f194 = o->f17C + D_03003D98[11];
  o->f18C = o->f17C + D_03003D98[13];
  o->f198 = o->f17C + D_03003D98[16];
  o->f19C = o->f17C + D_03003D98[18];
  o->f14 = D_03003D98[15];
}
