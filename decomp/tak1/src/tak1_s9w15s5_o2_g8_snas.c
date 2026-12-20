#include "ps2_types.h"

extern s32 av1_s9w15s5_fn_0036c018(s32 a0);
extern u8 av1_s9w15s5_g_0044e3c0[0x400];
extern void *av1_s9w15s5_g_0042cff8;
extern void av1_s9w15s5_fn_0036a358(void *a0, void *a1, u32 a2, u32 a3, u32 t0, u32 t1);
extern void av1_s9w15s5_fn_0036a790(void *addr);
extern void av1_s9w15s5_fn_0036a870(s32 a0, s32 a1);

void av1_s9w15s5_00369798(u32 a0) {
    u32 *v0;
    s32 v1;

    v1 = 0xff;
    v0 = (u32 *)((((size_t)av1_s9w15s5_g_0044e3c0 & 0x0fffffff) | 0x20000000) + 0x3fc);
    do {
        *v0 = a0;
        v1 -= 1;
        v0 -= 1;
    } while (v1 >= 0);
    av1_s9w15s5_fn_0036c018(0);
    av1_s9w15s5_fn_0036a358(av1_s9w15s5_g_0042cff8, av1_s9w15s5_g_0044e3c0, 0, 0, 0x2d0, 0x3c0);
    av1_s9w15s5_fn_0036a790(av1_s9w15s5_g_0042cff8);
    av1_s9w15s5_fn_0036a870(0, 0);
}
