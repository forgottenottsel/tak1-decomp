#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct av1_s_4374b0 {
    u8 pad0[0xd0];
    s32 fd0;
};

extern u8 av1_s9w17s4_g_004374b0[0xe0];
extern void av1_s9w17s4_fn_00253b30(void);
extern void av1_s9w17s4_fn_00253ec8(void *self);
extern void av1_s9w17s4_fn_00254ac8(void);
extern void av1_s9w17s4_fn_0025a838(s32 free_aux);
extern void av1_s9w17s4_fn_0025bf80(void *s0);

void av1_s9w17s4_00253288(s32 a0) {
    void **node = (void **)PS2_PTR(((struct av1_s_4374b0 *)av1_s9w17s4_g_004374b0)->fd0);
    if (node != NULL) {
        do {
            void **next = (void **)*node;
            av1_s9w17s4_fn_00253ec8(node);
            node = next;
        } while (node != NULL);
    }
    av1_s9w17s4_fn_00254ac8();
    av1_s9w17s4_fn_0025bf80(av1_s9w17s4_g_004374b0);
    av1_s9w17s4_fn_00253b30();
    av1_s9w17s4_fn_0025a838(a0);
}
