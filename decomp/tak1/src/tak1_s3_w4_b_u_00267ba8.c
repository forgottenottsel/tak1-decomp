#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 *av1_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern u8 *av1_fn_002c4608(s32 a0, s32 a1, s32 a2, s32 a3);

struct P8 { u64 v; } __attribute__((packed));

struct Node {
    struct P8 data;
    s32 prev; /* struct Node * */
    s32 next; /* struct Node * */
};

struct List {
    s32 head; /* struct Node * */
    s32 tail; /* struct Node * */
    u32 pad;
    s32 count;
};

struct Node *func_00267BA8(struct List *list, s32 a1, s32 a2) {
    struct P8 *src = (struct P8 *)av1_fn_002c4608(a1, a2, 0, 0);
    struct Node *n;
    if (src == 0) {
        return 0;
    }
    n = (struct Node *)av1_fn_0021ca78(0x10, 0x10, 0);
    if (n == 0) {
        return 0;
    }
    n->data = *src;
    if (list->head == 0) {
        list->tail = PS2_ADDR(n);
        list->head = PS2_ADDR(n);
        n->next = 0;
        n->prev = 0;
    } else {
        n->next = 0;
        n->prev = list->tail;
        ((struct Node *)PS2_PTR(list->tail))->next = PS2_ADDR(n);
        list->tail = PS2_ADDR(n);
    }
    list->count++;
    return n;
}
