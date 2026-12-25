#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct s9_21e540_node {
    s32 next; /* struct s9_21e540_node * */
    u32 addr;
    u16 pad8;
    u16 flags;
    u32 size;
};

struct s9_21e540_list {
    u32 pad0;
    u32 f04;
    s32 head; /* struct s9_21e540_node * */
};

extern void av1_s9w8s3_fn_0021e4f8(void *a0, void *a1);

void av1_s9w8s3_0021e540(struct s9_21e540_list *arg0, struct s9_21e540_node *arg1) {
    struct s9_21e540_node *prev;
    struct s9_21e540_node *cur;

    arg1->flags = 0;
    if (arg0->head == 0) {
        arg1->next = arg0->head;
        arg0->head = PS2_ADDR(arg1);
        return;
    }
    cur = (struct s9_21e540_node *)PS2_PTR(arg0->head);
    if (cur->addr > arg1->addr) {
        arg1->next = PS2_ADDR(cur);
        arg0->head = PS2_ADDR(arg1);
        if (arg1->addr + arg1->size == cur->addr) {
            arg1->next = cur->next;
            arg1->size += cur->size;
            av1_s9w8s3_fn_0021e4f8(&arg0->f04, cur);
        }
        return;
    }
    prev = cur;
    while (prev->next != 0) {
        cur = (struct s9_21e540_node *)PS2_PTR(prev->next);
        if (cur->addr > arg1->addr) {
            arg1->next = PS2_ADDR(cur);
            prev->next = PS2_ADDR(arg1);
            if (arg1->addr + arg1->size == cur->addr) {
                arg1->next = cur->next;
                arg1->size += cur->size;
                av1_s9w8s3_fn_0021e4f8(&arg0->f04, cur);
            }
            if (prev->addr + prev->size == arg1->addr) {
                prev->next = arg1->next;
                prev->size += arg1->size;
                av1_s9w8s3_fn_0021e4f8(&arg0->f04, arg1);
            }
            return;
        }
        prev = cur;
    }
    if (prev->addr + prev->size == arg1->addr) {
        prev->size += arg1->size;
        av1_s9w8s3_fn_0021e4f8(&arg0->f04, arg1);
        return;
    }
    prev->next = PS2_ADDR(arg1);
    arg1->next = 0;
}
