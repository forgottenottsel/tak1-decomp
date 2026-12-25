#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0021d158(s32 a0);
extern void *av1_fn_00334220(void *p0, f32 f0, f32 f1);

struct Node {
    s32 prev; /* struct Node * */
    s32 next; /* struct Node * */
    f32 time;
};

struct Track {
    u8 pad[0x20];
    s32 head; /* struct Node * */
};

struct Node *func_00334648(struct Track *a0, f32 f12) {
    struct Node *cur;
    struct Node *n;

    if (a0->head == 0) {
        a0->head = PS2_ADDR((struct Node *)av1_fn_00334220(av1_fn_0021d158(0x10), f12, 0.0f));
    }

    cur = (struct Node *)PS2_PTR(a0->head);
    while (cur->time != f12) {
        if (f12 < cur->time) {
            n = (struct Node *)av1_fn_00334220(av1_fn_0021d158(0x10), f12, 0.0f);
            if (n != 0) {
                n->prev = cur->prev;
                n->next = PS2_ADDR(cur);
                if (cur->prev != 0) {
                    ((struct Node *)PS2_PTR(cur->prev))->next = PS2_ADDR(n);
                }
                cur->prev = PS2_ADDR(n);
                if (n->prev == 0) {
                    a0->head = PS2_ADDR(n);
                }
                return n;
            }
        } else if (cur->next == 0) {
            if ((cur->next = PS2_ADDR((struct Node *)av1_fn_00334220(av1_fn_0021d158(0x10), f12, 0.0f))) != 0) {
                ((struct Node *)PS2_PTR(cur->next))->prev = PS2_ADDR(cur);
            }
        }
        cur = (struct Node *)PS2_PTR(cur->next);
    }
    return cur;
}
