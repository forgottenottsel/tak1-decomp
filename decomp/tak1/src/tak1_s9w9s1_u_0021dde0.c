#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_s9w9s1_gp_00427e70[8]; /* no block, and the largest difference */

struct av1_s9w9s1_node_d {
    s32 next; /* struct av1_s9w9s1_node_d * */
    u32 pad4;
    u32 pad8;
    u32 size;
};

struct av1_s9w9s1_pair_d {
    s32 ptr; /* struct av1_s9w9s1_node_d * */
    u32 diff;
};

void *av1_s9w9s1_0021dde0(struct av1_s9w9s1_node_d *arg0, u32 arg1) {
    u32 diff;
    struct av1_s9w9s1_pair_d best;

    best = *(struct av1_s9w9s1_pair_d *)(void *)av1_s9w9s1_gp_00427e70;
    while (arg0 != NULL) {
        if (arg0->size >= arg1) {
            diff = arg0->size - arg1;
            if (diff == 0) {
                return arg0;
            } else if (diff < best.diff) {
                best.ptr = PS2_ADDR(arg0);
                best.diff = diff;
            }
        }
        arg0 = (struct av1_s9w9s1_node_d *)PS2_PTR(arg0->next);
    }
    return (struct av1_s9w9s1_node_d *)PS2_PTR(best.ptr);
}
