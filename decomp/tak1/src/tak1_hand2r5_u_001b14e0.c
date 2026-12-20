#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002286f0(s32 a0);
extern u8 av1_g_003fb820[];
extern s32 av1_fn_00212798(f32 v);
extern s32 av1_fn_00343040(const char *fmt, ...);
extern void av1_fn_0013e350(s32 a0, s32 a1);
extern u8 av1_g_003fb848[];

static __inline__ s32 cx_1b14e0(s32 a0) { f32 v; PS2_MMI_W0_F(v, PS2_LQ(PS2_PTR(a0 + 0x20))); return av1_fn_00212798(v); }
static __inline__ s32 cy_1b14e0(s32 a0) { f32 v; PS2_MMI_PROT3W_W1_NV(v, PS2_LQ(PS2_PTR(a0 + 0x20))); return av1_fn_00212798(v); }
static __inline__ s32 cz_1b14e0(s32 a0) { f32 v; PS2_MMI_PEXTUW_Z_W2_NV(v, PS2_LQ(PS2_PTR(a0 + 0x20))); return av1_fn_00212798(v); }

void func_001B14E0(s32 a0) {
    av1_fn_002286f0(a0);
    av1_fn_0013e350(5, av1_fn_00343040((const char *)av1_g_003fb820, cx_1b14e0(a0), cy_1b14e0(a0), cz_1b14e0(a0)));
    av1_fn_0013e350(6, av1_fn_00343040((const char *)av1_g_003fb848, av1_fn_00212798(*(f32 *)PS2_PTR(a0 + 0x30)),
                                       av1_fn_00212798(*(f32 *)PS2_PTR(a0 + 0x34))));
}
