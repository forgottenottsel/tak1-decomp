#include "ps2_types.h"

extern s32 av1_s9w9s1_fn_002218b0(void *a0);

struct av1_node_2218f0 {
    s32 unk0;
    struct av1_node_2218f0 *prev;
    struct av1_node_2218f0 *next;
};

struct av1_list_2218f0 {
    struct av1_node_2218f0 *head;
    struct av1_node_2218f0 *tail;
    s32 unk8;
    s32 count;
};

void av1_s9w9s1_002218f0(arg0, arg1)
    register struct av1_node_2218f0 *arg1;
    register struct av1_list_2218f0 *arg0;
{
    if (av1_s9w9s1_fn_002218b0(arg0) != 0) {
        arg0->head = arg0->tail = arg1;
        arg1->next = NULL;
        arg1->prev = NULL;
    } else {
        arg1->next = arg0->head;
        arg1->prev = NULL;
        arg0->head->prev = arg1;
        arg0->head = arg1;
    }
    arg0->count = arg0->count + 1;
}
