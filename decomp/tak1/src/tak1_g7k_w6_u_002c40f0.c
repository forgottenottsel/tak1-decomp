#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d098(void *a0);
extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_0021d348(void *a0);

typedef struct ListNode {
    s32 prev; /* struct ListNode * */
    s32 next; /* struct ListNode * */
    s32 data;
} ListNode;

typedef struct List {
    s32 head; /* ListNode * */
    s32 tail; /* ListNode * */
    u8 owns;
    s32 count;
} List;

static inline void clear_list(List *list) {
    while (list->head != 0) {
        ListNode *node = (ListNode *)PS2_PTR(list->head);
        list->head = node->next;
        if (((ListNode *)PS2_PTR(list->tail)) == node) {
            list->tail = node->prev;
        } else {
            ((struct ListNode *)PS2_PTR(node->next))->prev = node->prev;
        }
        if (list->owns != 0) {
            av1_fn_0021d2b8(node);
        } else {
            node->next = 0;
            node->prev = 0;
        }
        list->count--;
    }
}

void func_002C40F0(void *a0) {
    u8 *self = (u8 *)a0;
    void *p;
    List *list5;

    p = *(void **)(self + 0x0);
    if (p != 0) {
        av1_fn_0021d348(p);
    }
    *(void **)(self + 0x0) = 0;

    p = *(void **)(self + 0xc);
    if (p != 0) {
        av1_fn_0021d348(p);
    }
    *(void **)(self + 0xc) = 0;

    clear_list((List *)(self + 0x114));
    clear_list((List *)(self + 0x124));
    clear_list((List *)(self + 0x134));
    clear_list((List *)(self + 0x144));

    list5 = (List *)(self + 0x184);
    while (list5->head != 0) {
        ListNode *node = (ListNode *)PS2_PTR(list5->head);
        list5->head = node->next;
        if (((ListNode *)PS2_PTR(list5->tail)) == node) {
            list5->tail = node->prev;
        } else {
            ((struct ListNode *)PS2_PTR(node->next))->prev = node->prev;
        }
        if (list5->owns != 0) {
            if (node != 0) {
                if (node->data != 0) {
                    av1_fn_0021d098(PS2_PTR(node->data));
                }
                av1_fn_0021d2b8(node);
            }
        } else {
            node->next = 0;
            node->prev = 0;
        }
        list5->count--;
    }
}
