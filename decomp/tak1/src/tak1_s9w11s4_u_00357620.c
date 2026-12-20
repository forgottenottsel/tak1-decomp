#include "ps2_types.h"

extern void av1_s9w11s4_fn_0034d608(u8 *a0);
extern u8 *av1_s9w11s4_fn_00359ad8(u32 *a0);
extern s32 av1_s9w11s4_fn_0034f6f8(u8 *self);

struct av1_node_357620 {
    u8 pad[0x28];
    struct av1_node_357620 *next;
};

void av1_s9w11s4_00357620(register u8 *a0) {
    struct av1_node_357620 *it;

    av1_s9w11s4_fn_0034d608(a0);
    it = (struct av1_node_357620 *)av1_s9w11s4_fn_00359ad8((u32 *)(a0 + 0x48));
    while (it != NULL) {
        av1_s9w11s4_fn_0034f6f8((u8 *)it);
        it = it->next;
    }
}
