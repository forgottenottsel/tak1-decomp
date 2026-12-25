#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc;
extern u8 av1_g_00441550[];
extern void av1_fn_002b5280(void *a0, s32 a1);
extern s32 av1_fn_002b5840(void *a0, f32 f12);
extern void av1_fn_002b68a8(void *a0, f32 f12);

struct Node {
    s32 prev; /* struct Node * */
    s32 next; /* struct Node * */
};

struct List {
    s32 head; /* struct Node * */
    s32 tail; /* struct Node * */
    s32 pad8;
    s32 count;
    s32 freelist; /* struct Node * */
};

struct Mgr {
    u8 pad0[0xc];
    s32 other; /* struct Node * */
    u8 pad10[0x18];
    s32 list; /* struct List * */
};

#define g_mgr (*(struct Mgr *)av1_g_00441550)

void func_002B4F50(void) {
    f32 dt = av1_g_0043f9bc;
    struct Node *node;
    struct Node *next;
    struct List *list;

    if (dt == 0.0f) {
        return;
    }
    next = (struct Node *)PS2_PTR(((struct List *)PS2_PTR(g_mgr.list))->head);
    if (next != 0) {
        do {
            struct Node *cur = next;
            next = (struct Node *)PS2_PTR(next->next);
            if (av1_fn_002b5840(cur, dt) == 0) {
                list = (struct List *)PS2_PTR(g_mgr.list);
                if (((struct Node *)PS2_PTR(list->head)) == cur) {
                    list->head = cur->next;
                } else {
                    ((struct Node *)PS2_PTR(cur->prev))->next = cur->next;
                }
                if (((struct Node *)PS2_PTR(list->tail)) == cur) {
                    list->tail = cur->prev;
                } else {
                    ((struct Node *)PS2_PTR(cur->next))->prev = cur->prev;
                }
                cur->prev = 0;
                cur->next = 0;
                list->count--;
                if (cur != 0) {
                    av1_fn_002b5280(cur, 2);
                    cur->prev = list->freelist;
                    list->freelist = PS2_ADDR(cur);
                }
            }
        } while (next != 0);
    }
    for (node = (struct Node *)PS2_PTR(g_mgr.other); node != 0; node = (struct Node *)PS2_PTR(node->next)) {
        av1_fn_002b68a8(node, dt);
    }
}
