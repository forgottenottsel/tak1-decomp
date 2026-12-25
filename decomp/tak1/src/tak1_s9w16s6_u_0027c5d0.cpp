#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern f32 av1_s9w16s6_g_0042b860;
extern s32 av1_s9w16s6_fn_0027c680(s32 a0, void *a1, s32 a2);
extern void av1_s9w16s6_fn_0027d028(void *a0);
extern s32 av1_s9w16s6_fn_0027d308(s32 a0, s32 a1, void *a2);

struct av1_27c5d0_elem {
    u8 data[0x1c0];
    av1_27c5d0_elem() {}
};

struct av1_27c5d0_ctx {
    struct av1_27c5d0_elem arr[5];
    u8 tail[0x10];
};

s32 av1_s9w16s6_0027c5d0(s32 a0, s32 a1, s32 a2) {
    struct av1_27c5d0_ctx ctx;

    av1_s9w16s6_fn_0027d028(&ctx);
    if (av1_s9w16s6_fn_0027d308(a1, a2, &ctx) == 0) {
        return 0;
    }
    *(f32 *)((u8 *)&ctx + 0x470) *= av1_s9w16s6_g_0042b860;
    return av1_s9w16s6_fn_0027c680(a0, &ctx, a2);
}

#ifdef __cplusplus
}
#endif
