#include "common.h"

typedef struct ScriptContext
{
  u8 unk0[0x78];
  u32 vars[12];
  struct ScriptContext *next;
} ScriptContext;
extern ScriptContext *D_030032B8;
extern ScriptContext *D_030001C4;
extern ScriptContext *D_030001C8;
// Script command: copies a variable into a local of the current script.
// args: destination local, source index, source kind (local, bank A, bank B, linked context's local).
void ScriptCmd_SetLocalVar(u8 *args)
{
  ScriptContext *script[2];
  switch (args[2])
  {
    case 0:
      script[0] = D_030032B8;
      script[0]->vars[args[0]] = script[0]->vars[args[1]];
      break;

    case 1:
      script[0] = D_030032B8;
      script[0]->vars[args[0]] = ((u32 *) D_030001C4)[args[1]];
      break;

    case 2:
      script[0] = D_030032B8;
      script[0]->vars[args[0]] = ((u32 *) D_030001C8)[args[1]];
      break;

    case 3:
      script[0] = (script[1] = D_030032B8);
      if (script[0]->next)
      {
        script[0]->vars[args[0]] = script[0]->next->vars[args[1]];
      }
      break;
  }
}
