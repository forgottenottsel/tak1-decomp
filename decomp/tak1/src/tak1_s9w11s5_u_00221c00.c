#include "ps2_types.h"

extern s32 av1_s9w11s5_fn_002218b0(void *a0);

struct av1_s9w11s5_00221c00_node {
    s32 f0;
    struct av1_s9w11s5_00221c00_node *prev;
    struct av1_s9w11s5_00221c00_node *next;
};

struct av1_s9w11s5_00221c00_list {
    struct av1_s9w11s5_00221c00_node *head;
    struct av1_s9w11s5_00221c00_node *tail;
    s32 f8;
    s32 count;
};

void av1_s9w11s5_00221c00(register struct av1_s9w11s5_00221c00_list *arg0, register struct av1_s9w11s5_00221c00_node *arg1) {
    if (av1_s9w11s5_fn_002218b0(arg0) != 0) {
        arg0->head = arg0->tail = arg1;
        arg1->next = NULL;
        arg1->prev = NULL;
    } else {
        arg1->next = NULL;
        arg1->prev = arg0->tail;
        arg0->tail->next = arg1;
        arg0->tail = arg1;
    }
    arg0->count++;
}
