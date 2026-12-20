#include "common.h"

typedef struct { u8 pad[0x64]; u32 flags; u8 rest[0x98]; u16 val; } Obj;
extern Obj *D_030032B8;
extern void sub_08004924(Obj *, void (*)(void));
extern void sub_08005B0C(void), sub_08005D80(void), sub_08005BB8(void);
extern u32 sub_08000DC8(void);
void sub_0800843C(void) { sub_08004924(D_030032B8, sub_08005B0C); D_030032B8->flags &= 0xFFFDFFFF; }
void sub_0800847C(void) { sub_08004924(D_030032B8, sub_08005D80); D_030032B8->val=(u8)sub_08000DC8(); D_030032B8->flags &= 0xFFFDFFFF; }
void sub_08008664(u8 *arg0) { if (*arg0 == 0) D_030032B8->flags |= 0x00800000; else D_030032B8->flags &= 0xFF7FFFFF; }
void sub_080083B4(void) { D_030032B8->pad[0x34]=0; D_030032B8->pad[0x30]=0; D_030032B8->pad[0x2C]=0; sub_08004924(D_030032B8,sub_08005BB8); D_030032B8->flags &= 0xFFFDFFFF; }
