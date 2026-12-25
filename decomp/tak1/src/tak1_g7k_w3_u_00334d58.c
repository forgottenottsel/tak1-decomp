#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Node {
    s32 prev; /* struct Node * */
    s32 next; /* struct Node * */
    f32 val;
};

struct Track {
    s32 pad0;
    f32 time;
    s32 pad8[3];
    s32 cur; /* struct Node * */
    s32 next; /* struct Node * */
    s32 pad1c;
    s32 head; /* struct Node * */
};

void func_00334D58(struct Track *a0, f32 f12) {
    a0->time = f12;
    if (a0->cur == 0) {
        a0->cur = a0->head;
        if (a0->cur == 0) {
            return;
        }
    }

    if (f12 < ((struct Node *)PS2_PTR(a0->cur))->val) {
        while (((struct Node *)PS2_PTR(a0->cur))->prev != 0 && f12 < ((struct Node *)PS2_PTR(a0->cur))->val) {
            a0->cur = ((struct Node *)PS2_PTR(a0->cur))->prev;
        }
        a0->next = a0->cur;
        if (((struct Node *)PS2_PTR(a0->cur))->next != 0 && ((struct Node *)PS2_PTR(a0->cur))->val <= f12) {
            a0->next = ((struct Node *)PS2_PTR(a0->cur))->next;
        }
    } else {
        while (((struct Node *)PS2_PTR(a0->cur))->next != 0 && ((struct Node *)PS2_PTR(a0->cur))->val < f12) {
            a0->cur = ((struct Node *)PS2_PTR(a0->cur))->next;
        }
        a0->next = ((struct Node *)PS2_PTR(a0->cur))->next;
        if (a0->next == 0) {
            a0->next = a0->cur;
        }
    }
}
