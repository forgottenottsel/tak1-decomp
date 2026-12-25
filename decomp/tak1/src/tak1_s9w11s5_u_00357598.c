#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_s9w11s5_fn_0034d528(u8 *a0);
extern void *av1_s9w11s5_fn_00359ad8(void *a0);
extern void av1_s9w11s5_fn_0034f6c8(void *a0);

void av1_s9w11s5_00357598(register u8 *arg0) {
    struct av1_s9w11s5_00357598_node {
        u8 pad[0x28];
        s32 next;
    };
    struct av1_s9w11s5_00357598_node *sp0;
    av1_s9w11s5_fn_0034d528(arg0);
    sp0 = (struct av1_s9w11s5_00357598_node *)av1_s9w11s5_fn_00359ad8(arg0 + 0x48);
    while (sp0 != NULL) {
        av1_s9w11s5_fn_0034f6c8(sp0);
        sp0 = (struct av1_s9w11s5_00357598_node *)PS2_PTR(sp0->next);
    }
}
