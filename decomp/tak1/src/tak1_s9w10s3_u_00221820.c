#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct av1_s9w10s3_node {
    u8 pad[0x20];
    s32 prev; /* struct av1_s9w10s3_node * */
    s32 next; /* struct av1_s9w10s3_node * */
};

struct av1_s9w10s3_list {
    s32 head; /* struct av1_s9w10s3_node * */
    s32 tail; /* struct av1_s9w10s3_node * */
    s32 pad;
    s32 count;
};

void av1_s9w10s3_00221820(register struct av1_s9w10s3_list *list, register struct av1_s9w10s3_node *node)
{
    if (((struct av1_s9w10s3_node *)PS2_PTR(list->head)) == node) {
        list->head = node->next;
    } else {
        ((struct av1_s9w10s3_node *)PS2_PTR(node->prev))->next = node->next;
    }
    if (((struct av1_s9w10s3_node *)PS2_PTR(list->tail)) == node) {
        list->tail = node->prev;
    } else {
        ((struct av1_s9w10s3_node *)PS2_PTR(node->next))->prev = node->prev;
    }
    node->prev = 0;
    node->next = 0;
    list->count--;
}
