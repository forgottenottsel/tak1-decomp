#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_s9w16s4_g_0042c850;
extern s32 av1_s9w16s4_g_0042c854;
extern u8 av1_s9w16s4_g_004442a8[];
extern void av1_s9w16s4_fn_002c3a80(u8 *obj, void *a1, void *a2, void *a3, u8 *t0);

typedef struct OPENTAK_ALIGNED(16) {
    void *f00;
    u8 pad04[12];
    ps2_u128 f10;
    ps2_u128 f20;
    u8 f30;
} av1_msg_0018f7a0_t;

u8 av1_s9w16s4_0018f7a0(void *arg0, u8 *arg1, void *arg2, void *arg3) {
    av1_msg_0018f7a0_t msg;

    msg.f00 = arg0;
    msg.f10 = PS2_LQ(arg2);
    msg.f20 = PS2_LQ(arg3);
    msg.f30 = 0;
    av1_s9w16s4_fn_002c3a80(av1_s9w16s4_g_004442a8, (void *)0x30090, &msg, arg0, arg1);
    if (msg.f30 == 0 && (*(s32 *)arg1 & av1_s9w16s4_g_0042c854) == av1_s9w16s4_g_0042c850) {
        u8 *t0 = *(u8 **)(arg1 + 0x5e4);
        if (t0 != NULL) {
            av1_s9w16s4_fn_002c3a80(av1_s9w16s4_g_004442a8, (void *)0x30090, &msg, arg0, t0);
        }
    }
    return msg.f30;
}
