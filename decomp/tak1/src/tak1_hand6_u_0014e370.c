#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc[];
extern void av1_fn_0014c2c8(void *a0, s32 a1);
extern s32 av1_fn_0014c8b8(void *a0, f32 dt);
extern void av1_fn_0014e498(void *a0);
extern void av1_fn_0014e728(void *a0);

typedef struct { s32 prev, next; } Node;
typedef struct { s32 head, tail, pad8, count, freelist; } List;

static __inline__ s32 near_zero_(f32 v) {
    f32 a;
    PS2_FPU_ABS_S(a, v);
    return a < 1e-07f;
}

static __inline__ void unlink_(List *l, Node *n) {
    if (l->head == PS2_ADDR(n)) l->head = n->next;
    else ((Node *)PS2_PTR(n->prev))->next = n->next;
    if (l->tail == PS2_ADDR(n)) l->tail = n->prev;
    else ((Node *)PS2_PTR(n->next))->prev = n->prev;
    n->prev = 0;
    n->next = 0;
    l->count--;
}

static __inline__ void free_(List *l, Node *n) {
    if (n != 0) {
        av1_fn_0014c2c8(n, 2);
        n->prev = l->freelist;
        l->freelist = PS2_ADDR(n);
    }
}

void func_0014E370(u8 *self) {
    f32 dt = av1_g_0043f9bc[0];
    Node *n;
    Node *next;

    if (near_zero_(dt)) return;
    next = (Node *)PS2_PTR(((List *)(void *)(self + 0x1c))->head);
    while (next != 0) {
        n = next;
        next = (Node *)PS2_PTR(next->next);
        if (av1_fn_0014c8b8(n, dt) == 0) {
            List *l = (List *)(void *)(self + 0x1c);
            unlink_(l, n);
            free_(l, n);
        }
    }
    av1_fn_0014e728(self);
    av1_fn_0014e498(self);
}
