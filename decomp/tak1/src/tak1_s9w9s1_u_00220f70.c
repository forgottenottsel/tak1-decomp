#include "ps2_types.h"

extern void av1_s9w9s1_fn_0021d2b8(void *a0);

struct av1_s9w9s1_node_b {
    u8 pad[0x20];
    struct av1_s9w9s1_node_b *prev;
    struct av1_s9w9s1_node_b *next;
};

struct av1_s9w9s1_list_b {
    struct av1_s9w9s1_node_b *head;
    struct av1_s9w9s1_node_b *tail;
    u8 flag;
    u8 pad[3];
    s32 count;
};

void av1_s9w9s1_00220f70(register struct av1_s9w9s1_list_b *arg0, register struct av1_s9w9s1_node_b *arg1) {
    if (arg0->head == arg1) {
        arg0->head = arg1->next;
    } else {
        arg1->prev->next = arg1->next;
    }
    if (arg0->tail == arg1) {
        arg0->tail = arg1->prev;
    } else {
        arg1->next->prev = arg1->prev;
    }
    if (arg0->flag != 0) {
        av1_s9w9s1_fn_0021d2b8(arg1);
    } else {
        arg1->prev = NULL;
        arg1->next = NULL;
    }
    arg0->count = arg0->count - 1;
}
