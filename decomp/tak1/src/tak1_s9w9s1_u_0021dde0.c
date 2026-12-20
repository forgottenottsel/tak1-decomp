#include "ps2_types.h"

#if !defined(__mips__)
extern u8 av1_s9w9s1_gp_00427e70[16];
#else
extern u8 av1_s9w9s1_gp_00427e70[8];
#endif

struct av1_s9w9s1_node_d {
    struct av1_s9w9s1_node_d *next;
    u32 pad4;
    u32 pad8;
    u32 size;
};

struct av1_s9w9s1_pair_d {
    struct av1_s9w9s1_node_d *ptr;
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
                best.ptr = arg0;
                best.diff = diff;
            }
        }
        arg0 = arg0->next;
    }
    return best.ptr;
}
