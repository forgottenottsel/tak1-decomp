#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_s9w11s5_fn_002218b0(void *a0);

struct av1_s9w11s5_00221c00_node {
    s32 f0;
    s32 prev; /* struct av1_s9w11s5_00221c00_node * */
    s32 next; /* struct av1_s9w11s5_00221c00_node * */
};

struct av1_s9w11s5_00221c00_list {
    s32 head; /* struct av1_s9w11s5_00221c00_node * */
    s32 tail; /* struct av1_s9w11s5_00221c00_node * */
    s32 f8;
    s32 count;
};

void av1_s9w11s5_00221c00(register struct av1_s9w11s5_00221c00_list *arg0, register struct av1_s9w11s5_00221c00_node *arg1) {
    if (av1_s9w11s5_fn_002218b0(arg0) != 0) {
        arg0->head = arg0->tail = PS2_ADDR(arg1);
        arg1->next = 0;
        arg1->prev = 0;
    } else {
        arg1->next = 0;
        arg1->prev = arg0->tail;
        ((struct av1_s9w11s5_00221c00_node *)PS2_PTR(arg0->tail))->next = PS2_ADDR(arg1);
        arg0->tail = PS2_ADDR(arg1);
    }
    arg0->count++;
}
