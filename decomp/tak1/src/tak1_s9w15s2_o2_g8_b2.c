#include "ps2_vu0_mmi.h"

extern f32 av1_s9w15s2_fn_002be0f8(void *a0, s32 a1);
extern s32 av1_s9w15s2_fn_002be098(void *a0, s32 a1);
extern s32 av1_s9w15s2_fn_003821d0(u8 *a0, u8 *a1, s32 a2);
extern u32 av1_s9w15s2_fn_002be150(void *ctx_p, s32 slot, u8 *out_is_t4);
extern u8 *av1_s9w15s2_fn_00136bf8();
extern u8 *av1_s9w15s2_gp_00421628;
extern u8 av1_s9w15s2_g_00424178[];
extern void *av1_s9w15s2_fn_00122298(void *a0, u32 a1);
extern void *av1_s9w15s2_gp_00421f38;
extern void av1_s9w15s2_fn_001233c8(void *a0, void *a1, void *a2);
extern void av1_s9w15s2_fn_0021d348(u32 a0);
extern void av1_s9w15s2_fn_002bdf98(void *a0, s32 a1, s32 a2);
extern void av1_s9w15s2_fn_002bdfe0(void *a0, s32 a1, f32 f0);

void av1_s9w15s2_00173fd8(u8 *a0, s32 a1) {
    f32 sp0[4];
    s32 s2;
    f32 f22;
    f32 f21;
    f32 f20;
    s32 a2;

    av1_s9w15s2_fn_002be098(a0, a1);
    s2 = av1_s9w15s2_fn_002be098(a0, a1);
    f22 = av1_s9w15s2_fn_002be0f8(a0, a1);
    f21 = av1_s9w15s2_fn_002be0f8(a0, a1);
    f20 = av1_s9w15s2_fn_002be0f8(a0, a1);
    ((u8 *(*)(void *, ps2_s128, void *))av1_s9w15s2_fn_00136bf8)(av1_s9w15s2_gp_00421f38, *(ps2_s128 *)(*(u8 **)(a0 + 0xc8) + 0x40), sp0);
    a2 = 0;
    if (sp0[0] < f20) {
        a2 = 1;
        if (s2 == 0) {
            s2 = 1;
        }
    } else if (f21 < sp0[0]) {
        s2 = 0;
    }
    av1_s9w15s2_fn_002bdf98(a0, a1, a2);
    av1_s9w15s2_fn_002bdf98(a0, a1, s2);
    av1_s9w15s2_fn_002bdfe0(a0, a1, f22);
}
void av1_s9w15s2_0017dfa8(void *a0, s32 a1) {
    u8 sp0[16];
    u8 sp10[32];
    u32 s3;
    s32 s2;
    void *s1;

    s3 = av1_s9w15s2_fn_002be150(a0, a1, sp0);
    s2 = av1_s9w15s2_fn_002be098(a0, a1);
    s1 = av1_s9w15s2_fn_00122298(*(void **)((u8 *)av1_s9w15s2_gp_00421f38 + 0x218), s3);
    av1_s9w15s2_fn_003821d0(sp10, av1_s9w15s2_g_00424178, s2);
    av1_s9w15s2_fn_001233c8(av1_s9w15s2_gp_00421628 + 0x104, s1, sp10);
    if (sp0[0] != 0 && s3 != 0) {
        av1_s9w15s2_fn_0021d348(s3);
    }
}
