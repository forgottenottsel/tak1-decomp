#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_s9w9s4_fn_0035a1d8(void *self, s32 a1);

struct s9w9s4_35a078_node {
    u8 pad0[0xC];
    s32 prev; /* struct s9w9s4_35a078_node * */
    s32 next; /* struct s9w9s4_35a078_node * */
};

struct s9w9s4_35a078_list {
    s32 head; /* struct s9w9s4_35a078_node * */
    s32 tail; /* struct s9w9s4_35a078_node * */
    u8 own;
    u8 pad9[3];
    s32 count;
};

void av1_s9w9s4_0035a078(register struct s9w9s4_35a078_list *arg0, register struct s9w9s4_35a078_node *arg1) {
    if (((struct s9w9s4_35a078_node *)PS2_PTR(arg0->head)) == arg1) {
        arg0->head = arg1->next;
    } else {
        ((struct s9w9s4_35a078_node *)PS2_PTR(arg1->prev))->next = arg1->next;
    }
    if (((struct s9w9s4_35a078_node *)PS2_PTR(arg0->tail)) == arg1) {
        arg0->tail = arg1->prev;
    } else {
        ((struct s9w9s4_35a078_node *)PS2_PTR(arg1->next))->prev = arg1->prev;
    }
    if (arg0->own != 0) {
        if (arg1 != NULL) {
            av1_s9w9s4_fn_0035a1d8(arg1, 3);
        } else {
        }
    } else {
        arg1->prev = 0;
        arg1->next = 0;
    }
    arg0->count = arg0->count - 1;
}
