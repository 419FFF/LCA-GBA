#include "common.h"

typedef struct 
{
  s32 x;
  s32 y;
  s32 z;
} Position;
extern u8 *D_030032B0;                  /* list of all objects */
extern u8 *D_030032B8;                  /* object whose script is being run */
s32 sub_08003528(u8 *);                 /* create an object at a position */
s32 sub_0800493C(s32, s32);             /* select one of an object's scripts */
void sub_08004960(u8 *);                /* add to the active object list */
void sub_080115E8(s32, s32);            /* start a script */

/* Script command: detaches every object attached to the current one, optionally spawning an effect object at each.
   args: [0] 1 = move to the parent's position first, [1..2] script for the spawned object (0 = none). */
void sub_08006FE0(u8 *args)
{
  u8 *obj = D_030032B0;
  u8 *current = D_030032B8;
  u32 high = args[2] << 8;
  unsigned char zero;
  u32 script = args[1];
  script |= high;
  while (obj != 0)
  {
    u8 **parent = (u8 **) (obj + 0xB4);
    if ((*parent) == D_030032B8)
    {
      if (args[0] == 1)
      {
        *((Position *) obj) = *((Position *) ((*parent) + 0x20));
        *((Position *) (obj + 0x14)) = *((Position *) obj);
        *((Position *) (obj + 0x20)) = *((Position *) (obj + 0x14));
      }
      *parent = (u8 *) (*(obj + 0x13A) = (zero = 0));
      sub_08004960(obj);
      if (script != zero)
      {
        u8 *spawned = (u8 *) sub_08003528(obj + 0x20);
        D_030032B8 = spawned;
        sub_080115E8((s32) (spawned + 0xE4), sub_0800493C((s32) spawned, script));
        D_030032B8 = current;
      }
      obj[0x127] = 1;
    }
    obj = *((u8 **) (obj + 0x98));
  }

}
