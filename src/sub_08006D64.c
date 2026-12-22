#include "common.h"

struct ScriptObject { u8 pad[0x78]; s32 regs[8]; struct ScriptObject *next; u8 pad2[0xA8 - 0x9C]; struct ScriptObject *parent; };
enum { SRC_SELF, SRC_VARS_A, SRC_VARS_B, SRC_PARENT };
extern struct ScriptObject *D_030032B0;   /* object list head */
extern struct ScriptObject *D_030032B8;   /* object running the script */
extern s32 *D_030001C4;
extern s32 *D_030001C8;
/* Script command: sets a register in every child of the current object from the chosen source. args: dest, src index, source kind. */
void sub_08006D64(u8 *args) {
    struct ScriptObject *obj = D_030032B0;
    while (obj != 0) {
        if (D_030032B8 == obj->parent) {
            switch (args[2]) {
            case SRC_SELF:
                obj->regs[args[0]] = D_030032B8->regs[args[1]];
                break;
            case SRC_VARS_A:
                obj->regs[args[0]] = D_030001C4[args[1]];
                break;
            case SRC_VARS_B:
                obj->regs[args[0]] = D_030001C8[args[1]];
                break;
            case SRC_PARENT:
                obj->regs[args[0]] = D_030032B8->parent->regs[args[1]];
                break;
            }
        }
        obj = obj->next;
    }
}
