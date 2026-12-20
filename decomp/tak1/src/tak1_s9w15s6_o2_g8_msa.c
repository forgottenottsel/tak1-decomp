#include "ps2_types.h"

extern s32 av1_s9w15s6_fn_0018e1c0(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_s9w15s6_fn_002c5ea0(u8 *a0, s32 n);
extern s32 av1_s9w15s6_gp_00421f38;
extern u8 av1_s9w15s6_g_0042cdf0[];
extern void av1_s9w15s6_fn_0013dd08(s32 a0, u32 a1, s32 a2);
extern void av1_s9w15s6_fn_001c2518(u8 *self, u32 a1, u32 a2);

void av1_s9w15s6_001c2540(u8 *a0, u32 *a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3) {
    s32 lim;
    s32 idx;

    if (av1_s9w15s6_fn_002c5ea0(av1_s9w15s6_g_0042cdf0, 100) < t0) {
        lim = a2 - 1;
        idx = av1_s9w15s6_fn_0018e1c0(a3, (lim < t1) ? lim : t1, 0, lim);
        if (t3 == 0) {
            av1_s9w15s6_fn_0013dd08(av1_s9w15s6_gp_00421f38, a1[idx], t2);
        } else {
            av1_s9w15s6_fn_001c2518(a0, a1[idx], (u32)t2);
        }
    }
}
