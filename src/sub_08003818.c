#include "common.h"

typedef struct { s32 a, b, c; } V3;
typedef struct Obj Obj;
struct Obj {
    u8 pad0[0xC]; s32 x; s32 y; u8 pad14[0x20 - 0x14]; V3 pos; u8 pad2C[0x64 - 0x2C]; u32 flags;
    u8 pad68[0x94 - 0x68]; Obj *prev; Obj *next; Obj *f9C; u8 padA0[0xC]; Obj *prevActive; Obj *nextActive;
    u8 padB4[8]; u8 *adj; u8 padC0[0x10C - 0xC0]; u16 f10C; u8 pad10E[0x12A - 0x10E]; u8 dead; u8 active;
    u8 pad12C[0x138 - 0x12C]; u8 f138; u8 pad139; u8 f13A;
};
typedef struct { u8 pad[0xC]; u32 flags; u8 pad10[0x28]; s32 camX; s32 camY; } Game;
typedef struct { s32 x0, y0, x1, y1; } Rect;
extern Obj *D_030033D4;
extern Obj *D_030032B0;
extern Obj *D_030032BC;
extern Rect D_03003D24;
extern Game *D_03000A18;
extern u16 D_030032B4;
extern s16 D_03003D18;
extern u16 D_03003D1A;
extern Obj *D_03003518[];
extern void sub_08003474(Obj *);
extern void sub_0800373C(Obj *);

static inline void Destroy(Obj *o)
{
    if (o->prev)
        o->prev->next = o->next;
    else
        D_030032B0 = o->next;
    if (o->next)
        o->next->prev = o->prev;
    if (o)
    {
        D_030032B4--;
        D_03003D18++;
        D_03003518[D_03003D18] = o;
    }
}

static inline void Activate(Obj *o)
{
    if (!o->active)
    {
        o->prevActive = D_030032BC;
        D_030032BC = o;
        o->nextActive = 0;
        if (o->prevActive)
            o->prevActive->nextActive = o;
        o->f13A = 0;
        o->active = 1;
        D_03003D1A++;
    }
}

static inline void Deactivate(Obj *o)
{
    if (o->active)
    {
        if (o->nextActive)
            o->nextActive->prevActive = o->prevActive;
        else
            D_030032BC = o->prevActive;
        if (o->prevActive)
            o->prevActive->nextActive = o->nextActive;
        o->active = 0;
        D_03003D1A--;
    }
}

static inline void Project(Obj *o, V3 v)
{
    s32 a = v.a;
    o->x = (v.c + a) * 2;
    o->y = v.a - v.c + v.b;
    o->x >>= 8;
    o->y >>= 8;
}

void sub_08003818(void)
{
    Obj *o;
    Rect r;
    u16 n;

    if (D_030033D4 == 0)
        D_030033D4 = D_030032B0;
    o = D_030033D4;
    D_03003D24.x0 = D_03000A18->camX - 0x40;
    D_03003D24.y0 = D_03000A18->camY - 0x40;
    D_03003D24.x1 = D_03000A18->camX + 0xF0;
    D_03003D24.y1 = D_03000A18->camY + 0xA0;
    r.x0 = D_03000A18->camX - 100;
    r.y0 = D_03000A18->camY - 100;
    r.x1 = D_03000A18->camX + 340;
    r.y1 = D_03000A18->camY + 260;
    n = 0x10;
    while (o != 0 && n-- != 0)
    {
        if (o->f13A == 0)
        {
            if (o->dead)
                Destroy(o);
            else if (!(o->flags & 0x20))
            {
                if (o->f138 & 4)
                    Activate(o);
                else if (!(D_03000A18->flags & 0x10))
                {
                    Project(o, o->pos);
                    if (o->adj)
                    {
                        o->x -= o->adj[0];
                        o->y -= o->adj[1];
                    }
                    if (o->x >= r.x0 && o->x <= r.x1 && o->y >= r.y0 && o->y <= r.y1)
                    {
                        if (o->f10C && !o->f9C)
                            sub_0800373C(o);
                        Activate(o);
                    }
                    else if (o->flags & 0x200000)
                        sub_08003474(o);
                    else if (o->flags & 0x400000)
                        Activate(o);
                    else
                        Deactivate(o);
                }
            }
        }
        o = o->next;
    }
    D_030033D4 = o;
}
