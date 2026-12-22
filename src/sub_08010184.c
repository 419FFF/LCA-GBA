#include "common.h"

typedef struct {
    u8 pad0[0x17C];
    s32 assets;         /* base address of the asset archive */
    u8 pad180[4];
    s32 *animOffsets;   /* offset of each animation in the archive */
} Game;
extern Game *D_03000A18;
extern s16 D_03004020, D_03004022, D_03004024, D_03004026, D_03004028, D_0300402A, D_0300402C;
extern s32 sub_0800AC14(s32 *);  /* read u8 and advance */
extern s16 sub_0800AC20(s32 *);  /* read u16 and advance */

static inline s16 ReadAnimCode(s32 anim)
{
    Game *game = D_03000A18;
    s32 data = game->assets + game->animOffsets[anim];
    sub_0800AC14(&data);
    sub_0800AC14(&data);
    sub_0800AC20(&data);
    return sub_0800AC20(&data);
}

/* Loads the code each of the seven button poses is checked against, from the header of its animation. */
void sub_08010184(void)
{
    D_03004020 = ReadAnimCode(0xD5);
    D_03004022 = ReadAnimCode(0xD6);
    D_03004024 = ReadAnimCode(0xD7);
    D_03004026 = ReadAnimCode(0xD8);
    D_03004028 = ReadAnimCode(0xD9);
    D_0300402A = ReadAnimCode(0xDA);
    D_0300402C = ReadAnimCode(0xED);
}
