#include "common.h"

typedef struct 
{
  u8 pad[0x78];
  u32 count[4];
  u8 tail[0x10];
  u32 next;
  u8 more[0x6A];
  u16 id;
} Node;
typedef struct 
{
  u8 pad[0x20];
  s32 x;
  u8 gap[4];
  s32 y;
  u8 rest[0x3C];
  u32 flags;
} Sprite;
typedef struct 
{
  u8 pad[0xD0];
  u32 pending;
  u8 gap[0x2C];
  u16 timer;
} Obj;
extern Node *D_030032B0;
extern u8 *D_03000A18;
extern u32 *D_03003D3C;
extern u8 *D_03003D40;
extern void sub_080116A4(void *, u32);
extern void sub_08003474(void *);
void sub_0800825C(u8 *a)
{
  Node *n = D_030032B0;
  u8 *new_var;
  new_var = a;
  while (n)
  {
    if (n->id == new_var[0])
    {
      n->count[new_var[1]] = new_var[2];
    }
    n = (Node *) n->next;
  }

}

void sub_0800AE04(Sprite *p);
void sub_08011464(Obj *p);
void sub_0800A718(u8 index);
