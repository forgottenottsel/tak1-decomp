#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0);
extern void av1_fn_003290d8(s32 a0, f32 a, f32 b, f32 c);
extern f32 av1_g_0042b860;
extern void av1_fn_00328af8(s32 a0, f32 a, f32 b, f32 c);

static __inline__ f32 d2r_16b548(f32 a) { return av1_g_0042b860 * a; }

void func_0016B548(s32 a0) {
    s32 o = av1_fn_002be098(a0);
    s32 vt = *(s32 *)PS2_PTR(o);
    s32 p = PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(vt + 0x34))(o + *(s16 *)PS2_PTR(vt + 0x30));
    s32 c = *(s32 *)PS2_PTR(a0 + 0xc8);
    if (p != 0) {
        f32 y;
        f32 x;
        PS2_MMI_PROT3W_W1_NV(y, PS2_LQ(PS2_PTR(p + 0x2c0)));
        av1_fn_003290d8(c, y, 0.0f, 0.0f);
        PS2_MMI_W0_F(x, PS2_LQ(PS2_PTR(p + 0x2c0)));
        av1_fn_00328af8(p, x + d2r_16b548(100.0f), 0.5f, 0.0f);
    }
}
