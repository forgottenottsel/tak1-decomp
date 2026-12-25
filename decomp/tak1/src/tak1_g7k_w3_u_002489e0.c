#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct node_002489e0;

struct list_002489e0 {
    s32 base; /* u8 * */
    s32 pad_04;
    s32 pad_08;
    s32 head;
    u32 tail;
};

struct vtbl_002489e0 {
    s32 pad_00;
    s32 pad_04;
    s16 delta;
    s16 pad_0a;
    s32 fn;
};

struct node_002489e0 {
    s32 list; /* struct list_002489e0 * */
    u32 prev;
    u32 next;
    s32 self;
    s32 vtbl; /* struct vtbl_002489e0 * */
};

struct holder_002489e0 {
    s32 pad_00;
    s32 pad_04;
    s32 node; /* struct node_002489e0 * */
};

s32 func_002489e0(u8 *a0) {
    struct holder_002489e0 *h = (struct holder_002489e0 *)(a0 + 0x4c);
    struct node_002489e0 *n = (struct node_002489e0 *)PS2_PTR(h->node);
    if (n != 0) {
        if (n->list != 0) {
            struct list_002489e0 *list;
            PS2_CALLFN(void, (void *, s32), ((struct vtbl_002489e0 *)PS2_PTR(n->vtbl))->fn)((u8 *)n + ((struct vtbl_002489e0 *)PS2_PTR(n->vtbl))->delta, 2);
            list = (struct list_002489e0 *)PS2_PTR(n->list);
            if (n->self == list->head) {
                u32 prev = n->prev;
                list->tail = prev;
                if (prev == 0xffffffffU) {
                    list->head = 0;
                } else {
                    struct node_002489e0 *p = (struct node_002489e0 *)(((u8 *)PS2_PTR(list->base)) + prev);
                    s32 s = p->self;
                    list->head = s;
                    p->next = (u32)s;
                }
            } else {
                ((struct node_002489e0 *)(((u8 *)PS2_PTR(list->base)) + n->next))->prev = n->prev;
                if (n->prev == 0xffffffffU) {
                    h->node = 0;
                    return 1;
                }
                ((struct node_002489e0 *)(((u8 *)PS2_PTR(list->base)) + n->prev))->next = n->next;
            }
        } else {
            PS2_CALLFN(void, (void *, s32), ((struct vtbl_002489e0 *)PS2_PTR(n->vtbl))->fn)((u8 *)n + ((struct vtbl_002489e0 *)PS2_PTR(n->vtbl))->delta, 3);
        }
    }
    h->node = 0;
    return 1;
}
