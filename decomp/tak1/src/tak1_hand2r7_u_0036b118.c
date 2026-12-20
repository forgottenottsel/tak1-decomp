#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0036afa8(s32 a0);
extern u8 av1_g_003e8d50[];
extern s32 av1_fn_0038e098(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0, u8 *t1, s32 t2, s32 t3, s32 s0);
extern void av1_fn_0038b480(s32 a0);
extern s32 av1_g_003e7ba8[];
extern u8 av1_g_003e7c00[];

s32 func_0036B118(void) {
    if (av1_fn_0036afa8(2) == 0) {
        return 0;
    }
    if (av1_fn_0038e098(av1_g_003e8d50, 0xe, 0, 0, 0, av1_g_003e7c00, 4, 0, 0) < 0) {
        av1_fn_0038b480(av1_g_003e7ba8[0]);
        return 0;
    }
    {
        s32 val = *(s32 *)PS2_PTR((u32)PS2_ADDR(av1_g_003e7c00) | 0x20000000U);
        av1_fn_0038b480(av1_g_003e7ba8[0]);
        return val;
    }
}
