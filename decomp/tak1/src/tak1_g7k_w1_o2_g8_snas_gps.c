#include "ps2_types.h"

extern s32 av1_fn_00288530(void);
extern s32 av1_fn_00349b70(s32 a0, void *a1);
extern s32 av1_fn_0034af38(s32 a0, u8 *a1, s32 a2);
extern s32 av1_g_0042b988;
extern s32 av1_gp_00429818;
extern s32 av1_gp_0042981c;
extern u8 *av1_g_00421f38;
extern u8 av1_g_00429830[];
extern u8 av1_gp_00420c74;
extern void av1_fn_001154f8(void);
extern void av1_fn_00138a88(u8 *a0, s32 a1, u8 a2, u8 a3);
extern void av1_fn_0033b0f8(u8 *arg0, s32 arg1, f32 fparg0);
extern void av1_fn_00349bf8(s32 a0, s32 a1, s32 a2, s32 a3);

void func_00118D88(u8 *a0) {
    if (av1_gp_00420c74 == 0) {
        u8 *vt;
        av1_fn_001154f8();
        av1_fn_0033b0f8(a0 + 0xd2b0, 0, 0.2f);
        *(u8 *)(*(u8 **)(av1_g_00421f38 + 0x38d8) + 0x77add) = 0;
        vt = *(u8 **)(a0 + 0x1a0);
        (*(void (**)(u8 *))(vt + 0x3cc))(a0 + *(s16 *)(vt + 0x3c8));
        av1_fn_00138a88(av1_g_00421f38, 1, 1, 1);
    }
}
s32 func_00287B38(void *a0, s32 a1) {
    s32 tmp1;
    s32 tmp2;
    s32 ret;
    av1_gp_00429818 = av1_fn_00349b70(av1_g_0042b988, a0);
    tmp1 = av1_g_0042b988;
    av1_fn_00349bf8(tmp1, av1_fn_00288530(), a1, 1);
    tmp2 = av1_g_0042b988;
    ret = av1_fn_0034af38(tmp2, av1_g_00429830, av1_fn_00288530());
    av1_gp_0042981c = ret;
    return (u32)ret != 0;
}
