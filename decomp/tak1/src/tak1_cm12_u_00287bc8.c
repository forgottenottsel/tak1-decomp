#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042b988;
extern s32 av1_gp_00429814;
extern s32 av1_gp_0042981c;
extern s32 av1_gp_00429820;
extern s32 av1_gp_00429824;
extern u8 av1_gp_00429828;
extern u8 av1_g_00429838[];
extern u8 av1_g_00429840[];
extern s32 av1_fn_00349b70(s32 a0, s32 a1);
extern void av1_fn_00351500(s32 a0, s32 a1);
extern void av1_fn_00287d70(s32 a0);
extern s32 av1_fn_00288540(void);
extern s32 av1_fn_00288550(void);
extern void av1_fn_0034a130(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_fn_0034b000(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_0034b190(s32 a0, s32 a1, s32 a2);

static inline s32 nz(s32 v) { return v != 0; }

s64 func_00287BC8(s32 a0, s32 a1, s32 a2) {
    s64 r;
    av1_gp_00429814 = av1_fn_00349b70(av1_g_0042b988, a0);
    {
        s32 g = av1_g_0042b988;
        av1_fn_0034a130(g, av1_fn_00288540(), a1, 3);
    }
    {
        s32 g = av1_g_0042b988;
        av1_fn_0034a130(g, av1_fn_00288550(), a2, 3);
    }
    {
        s32 g = av1_g_0042b988;
        s32 s = PS2_ADDR(av1_g_00429838);
        av1_gp_00429820 = av1_fn_0034b000(g, s, av1_fn_00288540());
    }
    {
        s32 g = av1_g_0042b988;
        s32 s = PS2_ADDR(av1_g_00429840);
        av1_gp_00429824 = av1_fn_0034b190(g, s, av1_fn_00288550());
    }
    if (av1_gp_00429824) av1_fn_00351500(av1_gp_00429824, av1_gp_0042981c);
    av1_fn_00287d70(av1_gp_00429828);
    r = 0;
    if (av1_gp_00429814 && av1_gp_00429820) r = nz(av1_gp_00429824);
    return r;
}
