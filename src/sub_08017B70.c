#include "common.h"

typedef struct { u16 tick; u16 value; } EnvPoint;
typedef struct { u8 numPoints; u8 sustain; u8 loopStart; u8 loopEnd; EnvPoint points[1]; } Envelope;
typedef struct { u32 tick; u32 point; u32 nextPoint; u32 value; } EnvState;

#define ENV_NONE 0xFF
#define ENV_KEY_OFF 4

s32 sub_08019358(s32, s32); /* BIOS division */

/* Advances a sound envelope by one tick: interpolates its value and handles sustain and loop points. */
void sub_08017B70(u32 flags, Envelope *env, EnvState *state)
{
    s32 delta;
    u32 point = state->point;
    u32 nextPoint = state->nextPoint;
    u32 tick = state->tick;
    delta = point - nextPoint;
    if (delta != 0) {
        s32 base, rise, tmp, step;
        u32 p = (u32)env + point * 4;
        base = ((Envelope *)p)->points[0].tick;
        delta = tick - base;
        tmp = env->points[nextPoint].tick;
        base = tmp - base;
        rise = env->points[nextPoint].value;
        tmp = ((Envelope *)p)->points[0].value;
        rise -= tmp;
        step = sub_08019358(delta * rise, base);
        p = ((Envelope *)p)->points[0].value;
        rise = p + step;
        state->value = rise;
    } else
        state->value = env->points[nextPoint].value;
    tick++;
    if (tick >= env->points[nextPoint].tick) {
        point = nextPoint;
        nextPoint++;
        if (env->sustain != ENV_NONE && !(flags & ENV_KEY_OFF) && nextPoint > env->sustain) {
            nextPoint = env->sustain;
            point = nextPoint;
            tick = env->points[point].tick;
        } else if (env->loopStart != ENV_NONE && nextPoint > env->loopEnd) {
            nextPoint = env->loopStart;
            point = nextPoint;
            if (nextPoint != env->loopEnd)
                nextPoint++;
            tick = env->points[point].tick;
        } else if (nextPoint >= env->numPoints) {
            nextPoint--;
            tick--;
        }
    }
    state->point = point;
    state->nextPoint = nextPoint;
    state->tick = tick;
}
