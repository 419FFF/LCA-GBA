#include "common.h"

/* A script-driven state machine: each state has a script run on entry and an update script. */
struct StateScripts { u16 enterOffset; u16 updateOffset; };  /* from data */
struct StateMachine {
    u8 *data; struct StateScripts *states; u8 *updateScript;
    s32 previousValue;  /* per-state value, saved and restored with the state */
    s32 value;
    u8 previousState; u8 state;
};
struct ScriptCommand { void (*run)(u8 *args); u8 pad[0x44]; };
extern struct ScriptCommand D_0803158C[];
extern s32 *D_03004078;  /* bytes of arguments for each opcode */
extern u8 D_0300407C;    /* set when the state changes */

/* Returns to the previous state, either re-running its entry script or resuming it with its old value. */
void sub_080114AC(struct StateMachine *machine, s32 runEnterScript) {
    if ((u8)runEnterScript) {
        u8 *script;
        u8 opcode;
        u8 oldState = machine->previousState;
        script = machine->data + machine->states[oldState].enterOffset;
        machine->updateScript = machine->data + machine->states[oldState].updateOffset;
        machine->previousValue = machine->value;
        machine->value = 0;
        machine->previousState = machine->state;
        machine->state = oldState;
        D_0300407C = 1;
        opcode = *script++;
        while (opcode != 0) {
            D_0803158C[opcode].run(script);
            script += D_03004078[opcode];
            opcode = *script++;
        }
    } else {
        s32 oldValue;
        u8 oldState;
        machine->updateScript = machine->data + machine->states[machine->previousState].updateOffset;
        oldValue = machine->previousValue;
        oldState = machine->previousState;
        machine->previousValue = machine->value;
        machine->value = oldValue;
        machine->previousState = machine->state;
        machine->state = oldState;
        D_0300407C = 1;
    }
}
