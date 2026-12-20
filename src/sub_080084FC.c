#include "common.h"

struct S { u8 pad[100]; u32 f64; u32 f68; u32 f6c; u32 f70; u8 pad2[154]; u16 f10e; };
extern struct S *D_030032B8;
extern u8 sub_08000DC8(void);
extern void sub_08004924(struct S *, void *);
extern void sub_08005C50(void);
void sub_080084FC(void) {
    u8 a = sub_08000DC8();
    u8 b = sub_08000DC8();
    u32 c = (sub_08000DC8() >> 5) + 2;
    D_030032B8->f70 = (a << 16) | (b << 8) | c;
    D_030032B8->f10e = sub_08000DC8();
    sub_08004924(D_030032B8, sub_08005C50);
    D_030032B8->f64 &= 0xFFFDFFFF;
}
