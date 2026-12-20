#include "common.h"

typedef struct { u8 pad[4]; s32 f4; u8 pad8[0x10]; s32 f18; u8 pad1C[0x10]; s32 f2C; u8 pad30[0x10]; s32 f40; } Inner;
typedef struct { u8 pad[0xC]; Inner *in; } Outer;
typedef struct { u8 pad[0x10]; u8 f10; } Glob;
extern Outer *D_0300410C;
extern Glob *D_03000A18;
extern u8 D_08033C54[];
extern u8 D_08033C58[];
extern s32 sub_08000D58(s32);
extern u8 sub_0801AF24(s32, void *, s32);
extern void sub_08012680(s32, u8, s32);

void sub_08012BFC(void) {
    u8 r = 0;
    u8 t;
    s32 n;
    t = sub_0801AF24(D_0300410C->in->f4, D_08033C54, sub_08000D58(0x57));
    if (t > r) r = t;
    t = sub_0801AF24(D_0300410C->in->f18, D_08033C58, sub_08000D58(0x20));
    if (t > r) r = t;
    {
        s32 v = D_0300410C->in->f2C;
        const char *fmt = (const char *)D_08033C54;
        if (D_03000A18->f10 != 0) n = sub_08000D58(0x24); else n = sub_08000D58(0x25);
        t = sub_0801AF24(v, (void *)fmt, n);
    }
    if (t > r) r = t;
    t = sub_0801AF24(D_0300410C->in->f40, D_08033C54, sub_08000D58(0x4C));
    if (t > r) r = t;
    sub_08012680(8, r, 4);
}
