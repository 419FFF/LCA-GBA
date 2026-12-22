#include "common.h"

typedef struct { u8 pad0[0xC]; u32 flags; u8 pad10[4]; u8 unk14; u8 unk15; u8 pad16[4]; u8 mode; } Game;
typedef struct { u8 pad[0x138]; u8 unk138; } Object;
extern Object *sub_08003528(s32);                   /* allocates an object */
extern void sub_08004924(Object *, void *);         /* sets the object's state */
extern void sub_0800BD48(void);
extern void sub_0800BF50(void);
extern s32 sub_080195D0(u8, u8);                    /* unsigned modulo */
extern void sub_0801AE94(void *, s32, s32);         /* memset */
extern void sub_0800B314(void);
extern void sub_0800B804(void);
extern void sub_0800BA8C(void);
extern void sub_0800C064(void);
extern u8 D_03003E46, D_03003E47, D_03003E48, D_03003FB0, D_03003FB1, D_03005EDD;
extern u8 D_03003FB2[];
extern u8 D_03003E4C[];
extern u16 D_03003E4A;
extern Game *D_03000A18;

static inline void Clear(void *dst, s32 size)
{
  sub_0801AE94(dst, 0, size);
}

static inline void SpawnB314(void)
{
  Object *obj = sub_08003528(0);
  sub_08004924(obj, sub_0800B314);
  obj->unk138 = 4;
}

static inline void SpawnC064(void)
{
  Object *obj = sub_08003528(0);
  sub_08004924(obj, sub_0800C064);
  obj->unk138 |= 4;
}

/* Resets this stage's counters and spawns its controller objects, depending on the game mode (1 or 5). */
void sub_0800C16C(void)
{
  Game *game;
  Object *obj;

  D_03003E47 = (D_03003E46 = 0x28);
  D_03003E48 = 0x78;
  D_03003E4A = 0;
  sub_0801AE94(D_03003FB2, 0, 12);
  D_03003FB0 = (D_03003FB1 = 0);
  game = D_03000A18;
  switch (game->mode)
  {
    case 1:
      D_03005EDD = 0;
      game->unk15 = sub_080195D0(game->unk14, 3);
      obj = sub_08003528(0);
      obj->unk138 = 4;
      sub_08004924(obj, sub_0800BA8C);
      obj = sub_08003528(0);
      obj->unk138 = 4;
      sub_08004924(obj, sub_0800B804);
      sub_0800BD48();
      SpawnB314();
      Clear(D_03003E4C, 0x164);
      sub_0800BF50();
      break;
    case 5:
      game->flags &= ~0x200;
      D_03005EDD = 0;
      obj = sub_08003528(0);
      obj->unk138 = 4;
      sub_08004924(obj, sub_0800B804);
      sub_0800BF50();
      SpawnC064();
      break;
  }
}
