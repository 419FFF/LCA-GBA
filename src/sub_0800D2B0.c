#include "common.h"

struct ScriptObject { u8 pad00[0x64]; u32 flags; u8 pad68[0xC0]; u8 unk128; u8 pad129[0x14]; u8 mode; };
struct ScriptOwner { u8 pad00[0xE4]; u8 script; };
extern struct ScriptOwner *D_030032B8;                  /* object whose script is being run */
extern s32 sub_0800493C(struct ScriptOwner *, s32);     /* select one of the object's scripts */
extern void sub_080115E8(void *, s32);                  /* start a script */

/* Restarts the script that matches the object's mode, with it as the current script object. */
void sub_0800D2B0(struct ScriptObject *obj)
{
  u8 mode = obj->mode;
  struct ScriptOwner *previous = D_030032B8;
  D_030032B8 = (struct ScriptOwner *)obj;
  obj->flags &= ~2;
  switch (mode)
  {
  case 0:
    sub_080115E8(&D_030032B8->script, sub_0800493C(D_030032B8, 1));
    break;
  case 1:
    sub_080115E8(&D_030032B8->script, sub_0800493C(D_030032B8, 3));
    break;
  case 2:
    sub_080115E8(&D_030032B8->script, sub_0800493C(D_030032B8, 2));
    break;
  case 3:
    sub_080115E8(&D_030032B8->script, sub_0800493C(D_030032B8, 0));
    break;
  case 4:
    sub_080115E8(&D_030032B8->script, sub_0800493C(D_030032B8, 4));
    break;
  }
  obj->unk128 = 0;
  D_030032B8 = previous;
}
