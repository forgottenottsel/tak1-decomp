#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_s9w9s1_fn_002218b0(void *a0);

struct av1_node_2218f0 {
    s32 unk0;
    s32 prev; /* struct av1_node_2218f0 * */
    s32 next; /* struct av1_node_2218f0 * */
};

struct av1_list_2218f0 {
    s32 head; /* struct av1_node_2218f0 * */
    s32 tail; /* struct av1_node_2218f0 * */
    s32 unk8;
    s32 count;
};

void av1_s9w9s1_002218f0(arg0, arg1)
    register struct av1_node_2218f0 *arg1;
    register struct av1_list_2218f0 *arg0;
{
    if (av1_s9w9s1_fn_002218b0(arg0) != 0) {
        arg0->head = arg0->tail = PS2_ADDR(arg1);
        arg1->next = 0;
        arg1->prev = 0;
    } else {
        arg1->next = arg0->head;
        arg1->prev = 0;
        ((struct av1_node_2218f0 *)PS2_PTR(arg0->head))->prev = PS2_ADDR(arg1);
        arg0->head = PS2_ADDR(arg1);
    }
    arg0->count = arg0->count + 1;
}
