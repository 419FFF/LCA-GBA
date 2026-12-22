#include "common.h"

typedef struct { u16 *map; u8 pad[0x30]; } Lay;
typedef struct { u8 pad0[0xC]; s32 x; s32 y; u8 pad14[0xA8]; u8 *info; } Ent;
typedef struct {
    u8 pad0[0xC]; u32 flags; u8 pad10[6]; u8 unk16; u8 unk17; u8 pad18[0x20];
    s32 x; s32 y; u8 pad40[0x44]; Lay lay[4]; u8 pad154[0x16C - 0x154];
    void *unk16C; u8 pad170[0x1AC - 0x170]; u8 *text; Ent *ent;
} Big;
typedef struct { u8 pad0[0xFC]; u16 unkFC; u16 unkFE; u8 pad100[0x30]; u8 unk130; } Big2;
typedef struct { u8 pad0[0x20]; s32 x; s32 y; } Spr;
typedef struct { s32 x, y; } Vec2;
extern Big *D_03000A18;
extern Big2 *D_03000A1C;
extern Spr *D_03004104, *D_03004108;
extern u8 D_03005EE8, D_03005EE9;
extern u16 D_03004100, D_030009D0;
extern const u16 D_08033B3C[];
extern u8 D_080311B8[];
extern u32 sub_08011F58(u16);
extern void sub_08011FEC(void);
extern void sub_080120FC(void);
extern void sub_08019350(void *, void *, u32);
extern void sub_08000DFC(void *, void *);
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
static inline u8 WordLen(u8 *s)
{
    u8 n = 0;
    while (*s != ' ' && *s != 0) { s++; n++; }
    return n;
}
void sub_080121FC(u8 *s)
{
    Ent *e;
    Vec2 p, end;
    u16 *map;
    s8 row, col;
    s32 ok;
    s8 i, j;
    u8 len;
    s32 lim;
    u32 a, b;

    e = D_03000A18->ent;
    map = D_03000A18->lay[D_03000A18->unk17].map;
    ok = 0;
    if (D_03005EE8) {
        sub_08011FEC();
        D_03005EE9 = ok;
    }
    if (!D_03005EE9) {
        sub_080120FC();
        return;
    }
    p.x = (e->x - D_03000A18->x) / 8;
    p.y = (e->y - D_03000A18->y) / 8;
    p.y -= 8;
    p.x = CLAMP(p.x, 0, 10);
    p.y = CLAMP(p.y, 0, 10);
    end.x = (e->x - D_03000A18->x + (*e->info >> 1)) / 8;
    end.y = p.y + 6;
    if (end.x < p.x + 2) end.x = p.x + 2;
    if (end.x > 27) end.x = 27;
    for (i = 0; i < 7; i++)
        for (j = 0; j < 20; j++)
            map[(i + p.y) * 32 + (j + p.x)] = sub_08011F58(D_08033B3C[j + i * 20]);
    map[end.y * 32 + end.x] = 0;
    D_03004108->x = end.x * 8;
    D_03004108->y = end.y * 8;
    map += p.y * 32 + p.x;
    row = 1;
    col = 1;
    while (*s) {
        len = WordLen(s);
        lim = row <= 4 ? 19 : 18;
        if (col + len < lim) {
            while (len--)
                map[col++ + (row << 5)] = sub_08011F58(*s++);
            map[col++ + (row << 5)] = sub_08011F58(' ');
            if (*s) s++;
        } else {
            if (col == 1 && row <= 4) {
                while (*s != ' ' && *s != 0) {
                    if (col < lim) {
                        map[col++ + (row << 5)] = sub_08011F58(*s++);
                    } else {
                        col = 1;
                        row++;
                        if (row > 5) break;
                    }
                }
                if (*s) s++;
            }
            col = 1;
            row++;
            if (row > 5) {
                if (*s) {
                    D_03004104->x = (p.x + 18) * 8;
                    D_03004104->y = (p.y + 5) * 8;
                    map[5 * 32 + 18] = 0;
                    ok = 1;
                } else {
                    ok = 0;
                }
                break;
            }
        }
    }
    if (D_03004100 == 0) {
        if (D_030009D0 & 1) {
            if (ok) {
                D_03000A18->text = s;
            } else {
                D_03000A18->flags &= ~8;
                a = 0;
                sub_08019350(&a, D_03000A18->lay[D_03000A18->unk16].map, 0x01000200);
                b = 0;
                sub_08019350(&b, D_03000A18->lay[D_03000A18->unk17].map, 0x01000200);
                sub_08000DFC(D_03000A18->unk16C, D_080311B8);
                D_03000A1C->unk130 = 0;
                D_03000A1C->unkFE = 0;
                D_03000A1C->unkFC = 0;
                D_03005EE8 = 1;
                D_03005EE9 = 0;
            }
        }
        if (D_030009D0 & 2) {
            D_03000A18->flags &= ~8;
            b = 0;
            sub_08019350(&b, D_03000A18->lay[D_03000A18->unk16].map, 0x01000200);
            a = 0;
            sub_08019350(&a, D_03000A18->lay[D_03000A18->unk17].map, 0x01000200);
            sub_08000DFC(D_03000A18->unk16C, D_080311B8);
            D_03005EE8 = 1;
            D_03005EE9 = 0;
            D_03000A1C->unk130 = 0;
            D_03000A1C->unkFE = 0;
            D_03000A1C->unkFC = 0;
        }
    } else {
        D_03004100--;
    }
}
