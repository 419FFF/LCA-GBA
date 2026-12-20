#include "common.h"

typedef struct Node { struct Node *next; int n; char *items; } Node;
typedef int (*F)(void*);
int sub_0801D70C(char *a, F cb)
{
    int r = 0;
    Node *l = (Node*)(a + 0x1d8);
    while (l) {
        char *p = l->items;
        int n = l->n;
        while (--n >= 0) {
            if (*(short*)(p + 12))
                r |= cb(p);
            p += 0x58;
        }
        l = l->next;
    }
    return r;
}
