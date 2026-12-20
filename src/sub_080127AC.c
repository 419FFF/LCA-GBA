#include "common.h"

typedef struct { u32 p0; u8 pad[0x30]; } Ent;
typedef struct { u8 p[0x16]; u8 a16; u8 a17; u8 p2[2]; u8 a1a; u8 a1b; u8 p3[0x84-0x1C]; Ent e[1]; } G;
typedef struct { u8 p[0x128]; u8 f; } H;
extern G *D_03000A18;
extern H *D_03000A1C;
extern void *D_0300410C;
extern u8 D_03004110, D_03005F8C, D_03005F78[], D_080311B8[];
extern void sub_08019350(void *, u32, u32);
extern void sub_08000DFC(u32, void *);
extern void sub_08018120(void);
void sub_080127AC(void)
{
    u32 a, b;
    D_03005F8C = 1;
    D_03000A18->a1b = 0;
    D_0300410C = D_03005F78;
    D_03004110 = 0;
    a = 0;
    sub_08019350(&a, D_03000A18->e[D_03000A18->a17].p0, 0x01000200);
    b = 0;
    sub_08019350(&b, D_03000A18->e[D_03000A18->a16].p0, 0x01000200);
    sub_08000DFC(*(u32 *)((u8 *)D_03000A18 + 0x16C), D_080311B8);
    if (D_03000A18->a1a != 5) {
        D_03000A1C->f = 0;
        sub_08018120();
    }
}
