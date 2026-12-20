#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_004371b0[];
extern void av1_fn_0024ce68(void);
extern u8 av1_g_003e58b0[];
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad0;
extern s32 av1_gp_00428ad4;

static __inline__ void st(s32 n, u64 d, s32 reg) {
    u64 *p = (u64 *)PS2_PTR(n * 16 + av1_gp_00428ad4);
    p[0] = d;
    p[1] = reg;
    av1_gp_00428ad0 = n + 1;
}

void func_002ACDB8(void) {
    s32 lim = 32;
    u64 *src;
    u64 d;
    s32 n;
    s32 c;
    av1_g_004371b0[0x38] = 0;
    av1_g_004371b0[0x2c] = 0;
    av1_g_004371b0[0x11c] = 0;
    av1_g_004371b0[0x110] = 0;
    av1_g_004371b0[0x44] = 0;
    av1_g_004371b0[0x50] = 0;
    av1_fn_0024ce68();
    src = (u64 *)av1_g_003e58b0;
    c = av1_gp_00428ad0;
    d = src[6];
    if (c == lim) av1_fn_003949b0();
    n = av1_gp_00428ad0;
    st(n, d, 0x40);
    n = av1_gp_00428ad0;
    d = src[4];
    if (n == lim) av1_fn_003949b0();
    n = av1_gp_00428ad0;
    st(n, d, 0x3b);
    av1_fn_003949b0();
}
