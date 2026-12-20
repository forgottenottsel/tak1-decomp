#include "ps2_types.h"
typedef struct N9 {
    u8 pad[0x24];
    struct N9 *prev;
    struct N9 *next;
} N9;
typedef struct L9 {
    N9 *head;
    N9 *tail;
    s32 pad;
    s32 count;
} L9;
extern s32 av1_s9w10s1_fn_00359f08(void *a0);
void av1_s9w10s1_00359c98(register L9 *a, register N9 *b)
{
    if (av1_s9w10s1_fn_00359f08(a) != 0) {
        a->head = a->tail = b;
        b->next = 0;
        b->prev = 0;
    } else {
        b->next = 0;
        b->prev = a->tail;
        a->tail->next = b;
        a->tail = b;
    }
    a->count++;
}
