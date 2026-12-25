#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct N9 {
    u8 pad[0x24];
    s32 prev; /* struct N9 * */
    s32 next; /* struct N9 * */
} N9;
typedef struct L9 {
    s32 head; /* N9 * */
    s32 tail; /* N9 * */
    s32 pad;
    s32 count;
} L9;
extern s32 av1_s9w10s1_fn_00359f08(void *a0);
void av1_s9w10s1_00359c98(register L9 *a, register N9 *b)
{
    if (av1_s9w10s1_fn_00359f08(a) != 0) {
        a->head = a->tail = PS2_ADDR(b);
        b->next = 0;
        b->prev = 0;
    } else {
        b->next = 0;
        b->prev = a->tail;
        ((N9 *)PS2_PTR(a->tail))->next = PS2_ADDR(b);
        a->tail = PS2_ADDR(b);
    }
    a->count++;
}
