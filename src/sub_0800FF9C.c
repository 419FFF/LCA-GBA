#include "common.h"

extern void sub_0800431C(s32, u16, s32);            /* sets an object's animation */
typedef struct { s32 object; u16 *anims; } AnimSet;
typedef struct { u8 pad[0x50]; s32 time; } Timer;
extern u16 D_03004020, D_03004022, D_03004024, D_03004026, D_03004028, D_0300402A, D_0300402C;
extern AnimSet D_03004044[];
extern AnimSet D_0300406C;
extern u16 D_03004074;                              /* entries used in D_03004044 */

/* When the timer's value hits one of seven cue times, switches the listed objects to that cue's animation. */
void sub_0800FF9C(Timer *timer) {
    u16 i;
    for (i = 0; i < D_03004074; i++) {
        s32 object = D_03004044[i].object;
        if (timer->time == D_03004020) sub_0800431C(object, D_03004044[i].anims[1], 0x19);
        if (timer->time == D_03004022) sub_0800431C(object, D_03004044[i].anims[2], 0x19);
        if (timer->time == D_03004024) sub_0800431C(object, D_03004044[i].anims[3], 0x19);
        if (timer->time == D_03004026) sub_0800431C(object, D_03004044[i].anims[4], 0x19);
        if (timer->time == D_03004028) sub_0800431C(object, D_03004044[i].anims[5], 0x19);
        if (timer->time == D_0300402A) sub_0800431C(object, D_03004044[i].anims[6], 0x19);
        else if (timer->time == D_0300402C) sub_0800431C(object, D_03004044[i].anims[0], 0x19);
    }
    if (timer->time == D_0300402C) sub_0800431C(D_0300406C.object, D_0300406C.anims[0], 0x19);
}
