#include "common.h"

extern u32 sub_08000DC8(void);
extern void sub_0801835C(s32, s32, s32);
typedef struct { u8 p[0x1A]; u8 f1a; u8 p2[0x34-0x1B]; u16 f34; } SB;
typedef struct { u8 p[0xFE]; u16 fFE; u8 p2[0x12F-0x100]; u8 f12f; u8 p3; u8 f131; } SC;
typedef struct { u8 p[0x2C]; s32 f2c, f30, f34; u8 p2[0x64-0x38]; u32 f64; u8 p3[0x11A-0x68]; s16 f11a; u8 p4[0x13D-0x11C]; u8 f13d; } P;
extern SB *D_03000A18;
extern SC *D_030032B8;
extern SC *D_03000A1C;
extern u16 D_030009CE;
extern u32 D_030009D8;
extern u8 D_03003FE4;
static inline u32 Rnd(void) {
    u32 v = sub_08000DC8();
    v <<= 24;
    return (0x03000000 & v) >> 24;
}
static inline void Step(u32 m) {
    if (!(D_030009D8 & m))
        sub_0801835C(Rnd() + 9, 0x3F, 0);
}

void sub_0800C888(P *p) {
    s32 m;
    if (p->f64 & 0x80) return;
    if (p->f11a != 0) return;
    if (p->f13d == 1 || p->f13d == 4) m = 7; else m = 15;
    {
        SB *b = D_03000A18;
        if (b->f1a == 5) {
            SC *c = D_030032B8;
            u16 keys;
            u32 t;
            do { do { keys = c->fFE; t = 0xF0; t &= keys; } while (0); } while (0);
            if (!t) return;
            if (c->f12f == 0 || c->f131 != 0) return;
            do { do { t = 0x300; t &= keys; } while (0); } while (0);
            if (t) return;
            Step(m);
        } else {
            u16 k2 = D_030009CE;
            u32 u = 0xF0;
            u &= k2;
            if (u) {
                SC *c = D_03000A1C;
                if (c->f12f != 0 && c->f131 == 0 && D_03003FE4 == 0 && b->f34 == 0
                    && (p->f2c != 0 || p->f30 != 0 || p->f34 != 0)) {
                    Step(m);
                }
            }
        }
    }
}
