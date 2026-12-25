#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Av1List {
    s32 head; /* u8 * */
    s32 tail; /* u8 * */
    s32 next_off;
    s32 prev_off;
};

void av1_s9w8s4_00217a18(void *arg0, u8 *arg1, u8 *arg2) {
    *(u8 **)(arg2 + ((struct Av1List *)arg0)->prev_off) = *(u8 **)(arg1 + ((struct Av1List *)arg0)->prev_off);
    if (*(u8 **)(arg2 + ((struct Av1List *)arg0)->prev_off) != NULL) {
        *(u8 **)(*(u8 **)(arg2 + ((struct Av1List *)arg0)->prev_off) + ((struct Av1List *)arg0)->next_off) = arg2;
    } else {
        ((struct Av1List *)arg0)->head = PS2_ADDR(arg2);
    }
    *(u8 **)(arg1 + ((struct Av1List *)arg0)->next_off) = *(u8 **)(arg2 + ((struct Av1List *)arg0)->next_off);
    if (*(u8 **)(arg1 + ((struct Av1List *)arg0)->next_off) != NULL) {
        *(u8 **)(*(u8 **)(arg1 + ((struct Av1List *)arg0)->next_off) + ((struct Av1List *)arg0)->prev_off) = arg1;
    } else {
        ((struct Av1List *)arg0)->tail = PS2_ADDR(arg1);
    }
    *(u8 **)(arg2 + ((struct Av1List *)arg0)->next_off) = arg1;
    *(u8 **)(arg1 + ((struct Av1List *)arg0)->prev_off) = arg2;
}
