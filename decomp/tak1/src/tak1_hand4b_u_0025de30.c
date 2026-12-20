#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_0021d158(s32);
extern void av1_fn_0025dee0(s32, s32);

struct N_25de30 {
s32 target;
f32 x;
f32 y;
s32 prev;
s32 next;
};

struct L_25de30 {
s32 head;
s32 tail;
s32 w8;
s32 count;
};

void func_0025DE30(s32 self, s32 target, f32 x, f32 y) {
struct N_25de30 *n;
struct L_25de30 *l;
s32 h;
if (target == 0) return;
av1_fn_0025dee0(self, target);
n = (struct N_25de30 *)PS2_PTR(av1_fn_0021d158(20));
if (n != 0) {
l = (struct L_25de30 *)PS2_PTR(self + 20);
h = l->head;
n->target = target;
n->x = x;
n->y = y;
if (h == 0) {
l->tail = (s32)PS2_ADDR(n);
l->head = (s32)PS2_ADDR(n);
n->prev = 0;
n->next = 0;
} else {
n->next = 0;
n->prev = l->tail;
((struct N_25de30 *)PS2_PTR(l->tail))->next = (s32)PS2_ADDR(n);
l->tail = (s32)PS2_ADDR(n);
}
l->count++;
}
}
