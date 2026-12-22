#include "common.h"

typedef struct
{
  u8 p0[0xE2];
  u8 cnt[4];
  s8 best;
  u8 p1[5];
  u16 v[4];
} Obj;
extern Obj *D_03000A18;
extern s16 D_03004334;

void sub_0800B718(void)
{
  u8 zeros = 0;
  int max = 0;
  u16 i, j;

  for (i = 0; i < D_03004334; i++)
  {
    if (D_03000A18->v[i] == 0)
      zeros++;
  }
  D_03000A18->best = -1;
  if (zeros != D_03004334)
  {
    for (j = 0; j < D_03004334; j++)
    {
      for (i = 0; i < D_03004334; i++)
      {
        if (j != i)
        {
          if (D_03000A18->v[j] > D_03000A18->v[i] && D_03000A18->v[j] > max)
          {
            max = D_03000A18->v[j];
            D_03000A18->best = j;
          }
        }
      }
    }
  }
  if (D_03000A18->best != -1)
    D_03000A18->cnt[D_03000A18->best]++;
}
