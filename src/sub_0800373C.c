#include "common.h"

typedef struct Node { u8 pad[0x64]; u32 flags; u8 p2[0x40]; void *owner; struct Node *next; struct Node *prev; u8 p3[0x74]; u8 st; u8 p4[2]; u8 act; } Node;
typedef struct Obj { u8 p0[0x14]; u8 pos14[0xC]; u8 pos20[0x7C]; Node *node; u8 p1[0x1C]; u8 *q; u8 p2[0x10]; s32 d0; u8 p3[0x38]; u16 w; } Obj;
extern Node *D_030032BC;
extern u16 D_03003D1A;
Node *sub_08003528(void *);
s32 sub_0800431C(void *, u16, s32);
s32 sub_0800441C(void *);
s32 sub_0800947C(void *, void *, void *, void *);
void sub_0800373C(Obj *o)
{
    if (o->d0 != 0) {
        Node *n;
        o->node = sub_08003528(o->pos20);
        n = o->node;
        if (n->act != 0) {
            if (n->prev != 0) {
                n->prev->next = n->next;
            } else {
                D_030032BC = n->next;
            }
            if (n->next != 0) {
                n->next->prev = n->prev;
            }
            n->act = 0;
            D_03003D1A--;
        }
        o->node->st = 12;
        sub_0800431C(o->node, o->w, 0);
        sub_0800441C(o->node);
        if (o->d0 != 0) {
            sub_0800947C(o, o->pos20, o->pos14, o->q + 0x10);
        }
        o->node->owner = o;
        o->node->flags |= 0x20;
        o->node->flags &= 0xFFFEFFFF;
    }
}
