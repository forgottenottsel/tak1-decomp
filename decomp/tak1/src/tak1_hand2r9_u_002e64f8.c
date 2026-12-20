#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad[8];
    s16 adj;
    u16 pada;
    void (*fn)(void *self, s32 flags);
} Vt_2e64f8;

typedef struct Node_2e64f8 {
    struct Node_2e64f8 *free_next;
    u32 pad4;
    Vt_2e64f8 *vt;
    struct Node_2e64f8 *prev;
    struct Node_2e64f8 *next;
} Node_2e64f8;

typedef struct {
    Node_2e64f8 *head;
    Node_2e64f8 *tail;
    u32 pad8;
    s32 count;
} List_2e64f8;

typedef struct {
    u8 pad[0x3c];
    List_2e64f8 list;
    Node_2e64f8 *free;
} Pool_2e64f8;

void func_002E64F8(Pool_2e64f8 *self, Node_2e64f8 *n) {
    List_2e64f8 *l;
    if (n == 0) {
        return;
    }
    l = &self->list;
    if (self->list.head == n) {
        self->list.head = n->next;
    } else {
        n->prev->next = n->next;
    }
    if (l->tail == n) {
        l->tail = n->prev;
    } else {
        n->next->prev = n->prev;
    }
    n->prev = 0;
    n->next = 0;
    l->count--;
    if (n != 0) {
        n->vt->fn((u8 *)n + n->vt->adj, 2);
        n->free_next = self->free;
        self->free = n;
    }
}
