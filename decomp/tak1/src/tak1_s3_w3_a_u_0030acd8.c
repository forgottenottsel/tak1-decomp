#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *ctx, s32 idx);
extern void av1_fn_002bdfe0(void *a0, s32 a1, f32 f0);

void func_0030ACD8(u8 *a0, s32 a1) {
    ps2_u128 v0, v1;
    ps2_u128 acc;
    f32 f;
    s32 bits;
    f32 out;
#if !defined(__mips__)
    v0 = (ps2_u128){0};
#endif
#if defined(__mips__)
#define F32_TO_S32_BITS(x) (*(s32 *)&(x))
#else
#define F32_TO_S32_BITS(x) ((s32)ps2_vu0j_from_f(x).lo)
#endif
    f = av1_fn_002be0f8(a0, a1);
    bits = F32_TO_S32_BITS(f);
    v1 = v0;
    PS2_VU0J_SETI_K(x, v1, bits);
    f = av1_fn_002be0f8(a0, a1);
    bits = F32_TO_S32_BITS(f);
    PS2_VU0J_SETI_K(y, v1, bits);
    f = av1_fn_002be0f8(a0, a1);
    bits = F32_TO_S32_BITS(f);
    PS2_VU0J_ONE(acc);
    PS2_VU0J_SETI_K(z, v1, bits);
    PS2_VU0J_V3(mul, xyzw, v1, v1, v1);
    PS2_VU0J_ADDAY_MADDZK(acc, v1);
    PS2_VU0J_QMFC2(out, acc);
    av1_fn_002bdfe0(a0, a1, out);
}
