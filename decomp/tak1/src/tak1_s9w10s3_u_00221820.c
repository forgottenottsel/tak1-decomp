#include "ps2_types.h"

struct av1_s9w10s3_node {
    u8 pad[0x20];
    struct av1_s9w10s3_node *prev;
    struct av1_s9w10s3_node *next;
};

struct av1_s9w10s3_list {
    struct av1_s9w10s3_node *head;
    struct av1_s9w10s3_node *tail;
    s32 pad;
    s32 count;
};

void av1_s9w10s3_00221820(register struct av1_s9w10s3_list *list, register struct av1_s9w10s3_node *node)
{
    if (list->head == node) {
        list->head = node->next;
    } else {
        node->prev->next = node->next;
    }
    if (list->tail == node) {
        list->tail = node->prev;
    } else {
        node->next->prev = node->prev;
    }
    node->prev = 0;
    node->next = 0;
    list->count--;
}
