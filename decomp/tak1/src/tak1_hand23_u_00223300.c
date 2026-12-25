#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428040;
extern s32 av1_gp_00428060;
extern s32 av1_g_70000014[];
extern s32 av1_g_70002084[];
extern s32 av1_g_70002088[];
extern s32 av1_fn_002233a0(void);
extern s32 av1_fn_00390218(void);
extern s32 av1_fn_00390260(void);
extern void av1_fn_00222688(void);
extern void av1_fn_00223680(void);
extern void av1_fn_00393cf0(s32 address);

/* Does the pending work, if there is any, and marks it as done. */
s32 func_00223300(void) {
    if (!av1_gp_00428040) return 0;
    av1_fn_00393cf0(0x13000000);
    if (!av1_gp_00428060) av1_fn_00390218();
    if (!av1_g_70000014[0] && av1_g_70002088[0] + 1 == av1_g_70002084[0] && !av1_fn_002233a0()) av1_fn_00222688();
    av1_gp_00428040 = 0;
    if (!av1_gp_00428060) av1_fn_00390260();
    av1_fn_00223680();
    return 0;
}
