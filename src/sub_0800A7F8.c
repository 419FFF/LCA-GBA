#include "common.h"

typedef struct { s32 a, b, c, d, e; u8 pad[0x20]; } Ent;
typedef struct {
    u8 p0[0xC]; u32 fC; u8 p10[8]; u8 f18, f19, f1A, f1B, f1C, f1D; u8 p1E[5]; u8 f23; u8 p24[4];
    u16 f28; u8 p2A[0xE]; s32 f38; s32 f3C; u8 p40[0x44];
    Ent ent[2];
    u8 pad[0x132 - 0x84 - 0x68]; u8 f132; u8 p133[0x15E - 0x133]; u8 f15E; u8 p15F[0x17C - 0x15F];
    u8 *f17C; u8 p180[0xC]; u32 *f18C; u8 p190[0x10]; s32 f1A0; s32 f1A4; u8 p1A8[0x10]; u8 *f1B8;
} G;
typedef struct { u8 p[0x28]; u8 b[4]; s32 f2C, f30, f34, f38; } Rec;
typedef struct { s32 f0, f4; u8 p8[0x24]; s32 f2C; } S1C8;
extern G *D_03000A18;
extern void *D_030001C4;
extern S1C8 *D_030001C8;
extern u8 D_030001CC[];
extern u8 D_030032AC;
extern u16 D_030032B6;
extern Rec *D_03003D38;
extern Rec D_03003D5C;
extern s32 D_03003E14;
extern s32 D_03003E24;
extern void sub_08000E24(void);
extern void sub_08002EEC(s32);
extern void sub_08004B0C(void *);
extern void sub_080090E8(void);
extern void sub_0800A4B8(u8);
extern void sub_0800CF78(void);
extern void sub_08019350(void *, void *, u32);
extern void sub_0801AE94(void *, s32, s32);

static inline void CopyBytes(u8 *dst, u8 *src)
{
    dst[0] = *src++;
    dst[1] = *src++;
    dst[2] = *src++;
    dst[3] = *src;
}

void sub_0800A7F8(u8 a0, u8 a1, u8 a2)
{
    s32 sp0;
    Rec *rec = (Rec *)(D_03000A18->f17C + D_03000A18->f18C[a0]);

    if (a0 == 0xFF)
        return;
    D_03000A18->f23 = 1;
    if (a1)
        sub_08002EEC(0);
    D_03000A18->fC |= 0x480;
    sub_08000E24();
    *(vu16 *)0x05000000 = 0;
    *(vu16 *)0x04000000 = 0;
    D_030032B6 = D_030032AC = 0;
    D_03000A18->f38 = D_03000A18->f3C = 0;
    D_03000A18->ent[D_03000A18->f18].b = D_03000A18->ent[D_03000A18->f19].c = 0;
    D_03000A18->ent[D_03000A18->f18].d = D_03000A18->ent[D_03000A18->f19].e = 0;
    sp0 = 0xA0;
    sub_08019350(&sp0, D_030001CC, 0x01000100);
    D_03003D38 = rec;
    { u8 *p=rec->b; u8 t; t=*p++; D_03003D5C.b[0]=t;
t=*p++; D_03003D5C.b[1]=t;
t=*p++; D_03003D5C.b[2]=t;
t=*p++; D_03003D5C.b[3]=t; }
    D_03003D5C.f2C = rec->f2C;
    D_03003D5C.f30 = rec->f30;
    D_03003D5C.f34 = rec->f34;
    D_03003D5C.f38 = rec->f38;
    D_03003E14 = 0x4000;
    if (!(D_03000A18->fC & 0x40)) {
        if (D_03000A18->f1A == 1 || D_03000A18->f1A == 5)
            sub_0801AE94(D_030001C4, 0, 0x200);
        D_030001C8->f4 = D_03003D5C.f2C;
        D_03000A18->f132 = 0;
    }
    sub_0800A4B8(D_03003D5C.b[0]);
    if (D_03000A18->f1A == 1)
        sub_080090E8();
    D_03000A18->f1D = D_03000A18->f1C = D_03003D5C.f30;
    if (!(D_03000A18->fC & 0x40)) {
        D_03000A18->f28 = 0xF;
        if (D_03003D5C.f2C != 0)
            D_030001C8->f4 = D_03003D5C.f2C * 600;
        else
            D_030001C8->f4 = 0xE808;
        D_030001C8->f2C = 0;
        D_03000A18->f1A0 = D_03000A18->f1A4;
    }
    if (a1)
        sub_08002EEC(1);
    D_03000A18->f15E = 0;
    if (D_03000A18->f1A == 1) {
        sub_0800CF78();
    } else if (D_03000A18->f1A == 5) {
        u8 *o = D_03000A18->f1B8;
        if (o != 0) {
            sub_08004B0C(o);
            D_03000A18->f38 = *(s32 *)(o + 0xC) - 0x68;
            D_03000A18->f3C = *(s32 *)(o + 0x10) - 0x38;
        }
    }
    D_03000A18->fC &= ~0x480;
    if (a2 == 0)
        D_03000A18->f23 = a2;
    else
        D_03003E24 = 1;
}
