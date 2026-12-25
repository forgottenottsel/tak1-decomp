#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_gp_0042ce80[16]; /* up, as a quadword */
extern u8 av1_gp_0042ce90[16]; /* gravity, as a quadword */
extern u8 av1_g_00446140[];
extern void av1_fn_002fd5c0(void *list);
extern void av1_fn_002fd620(void *list, s32 mode);

static __inline__ ps2_u128 vec(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Builds (first call at start-up) or tears down the file's static vectors and list. */
void func_002FE938(s32 starting, s32 priority) {
    if (priority != 0xffff) return;
    if (starting) {
        PS2_SQ(av1_gp_0042ce80, vec(0.0f, -1.0f, 0.0f));
        PS2_SQ(av1_gp_0042ce90, vec(0.0f, -9.81f, 0.0f));
        av1_fn_002fd5c0(av1_g_00446140);
    } else {
        av1_fn_002fd620(av1_g_00446140, 2);
    }
}
