#include "common.h"

typedef struct { u8 pad[0x2C]; s32 f2C; s32 pad30; s32 f34; u8 pad38[0xC]; s32 f44; s32 f48; s32 f4C; u8 pad50[0x14]; u32 f64; u8 pad68[0xBE]; s8 f126; } Obj;
extern Obj *D_030032B8;
extern u8 sub_08000DC8(void);
extern void sub_08004924(Obj *, void *);
extern void sub_080065AC(void);

void sub_080070A0(u8 *p) {
    u8 *q = p;
    s32 a[3];
    s32 v[3];
    a[0] = (sub_08000DC8() << 1) - 0xFE;
    a[1] = ~sub_08000DC8();
    a[2] = (sub_08000DC8() << 1) - 0xFE;
    v[0] = a[0] * *p / 256;
    v[1] = a[1] * *p / 256;
    v[2] = a[2] * *q / 256;
    D_030032B8->f2C = 0;
    D_030032B8->f34 = 0;
    D_030032B8->f44 = (v[0] << 10) / 128;
    D_030032B8->f48 = (v[1] << 10) / 32;
    D_030032B8->f4C = (v[2] << 10) / 128;
    if (D_030032B8->f126 == 0) D_030032B8->f126 = 1;
    sub_08004924(D_030032B8, sub_080065AC);
    D_030032B8->f64 &= 0xFFFDFFFF;
}
