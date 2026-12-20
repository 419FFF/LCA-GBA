#include "common.h"

typedef struct Actor {
    u8 pad0[4];
    s32 baseY;
    u8 pad8[0x10];
    s32 y;
    u8 pad1C[4];
    s32 x;
    s32 targetY;
    s32 z;
    u8 pad2C[0x38];
    u32 flags;
    u8 pad68[0x34];
    struct Actor *child;
    u8 padA0[0x60];
    u16 phase;
} Actor;
extern s32 sub_0800ADC8(s32, s32);
void sub_08005D80(Actor *actor) {
    extern const s16 D_0801F058[];
    const s16 *wave = D_0801F058;
    vu16 *phase = &actor->phase;
    Actor **child;
    u32 mask = 0xFF;
    s32 offset = wave[*(vu8 *)phase] * 5 - 0xA00;
    s32 y = actor->baseY + offset;
    actor->targetY = y;
    actor->y = y;
    *phase = (*phase + 4) & mask;
    child = &actor->child;
    if (*child && !(*(u32 *)0x030009D8 & 15) && (actor->flags & 0x400)) {
        s32 result = sub_0800ADC8(actor->x, actor->z);
        (*child)->targetY = result;
    }
}
