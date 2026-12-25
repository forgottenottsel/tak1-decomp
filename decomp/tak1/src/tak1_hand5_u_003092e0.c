#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 d);

void func_003092E0(s32 a0, s32 a1) {
    ps2_u128 s[2];
    ps2_u128 v;
    ps2_u128 b;
    ps2_u128 one;
    f32 f;
    f32 d;
#if !defined(__mips__)
    s[0] = PS2_U128_ZERO;
    s[1] = PS2_U128_ZERO;
#endif
    f = av1_fn_002be0f8(a0, a1);
    v = s[1]; PS2_VU0J_SETI_K(z, v, f); s[1] = v;
    f = av1_fn_002be0f8(a0, a1);
    v = s[1]; PS2_VU0J_SETI_K(y, v, f); s[1] = v;
    f = av1_fn_002be0f8(a0, a1);
    v = s[1]; PS2_VU0J_SETI_K(x, v, f); s[1] = v;
    f = av1_fn_002be0f8(a0, a1);
    v = s[0]; PS2_VU0J_SETI_K(z, v, f); s[0] = v;
    f = av1_fn_002be0f8(a0, a1);
    v = s[0]; PS2_VU0J_SETI_K(y, v, f); s[0] = v;
    f = av1_fn_002be0f8(a0, a1);
    b = s[0];
    PS2_VU0J_ONE(one);
    PS2_VU0J_SETI_K(x, b, f);
    {
    ps2_u128 a = s[1];
    PS2_VU0J_V3(sub, xyzw, a, a, b);
    PS2_VU0J_V3(mul, xyzw, a, a, a);
    s[0] = b;
    PS2_VU0J_ADDAY_MADDZK(one, a);
    }
    PS2_VU0J_QMFC2(d, one);
    av1_fn_002bdfe0(a0, a1, d);
}
