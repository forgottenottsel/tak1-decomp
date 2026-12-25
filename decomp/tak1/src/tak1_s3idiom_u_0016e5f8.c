#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *av1_fn_002be098(void);
extern f32 av1_fn_002be0f8(void *ctx, s32 idx);
extern void av1_fn_002060c0(u8 *self, const void *a1);

void func_0016E5F8(u8 *a0, s32 a1) {
    ps2_u128 s[4];
    u8 *p = av1_fn_002be098();
    f32 f = av1_fn_002be0f8(a0, a1);
#if !defined(__mips__)
    s[1] = PS2_U128_ZERO;
#endif
    { ps2_u128 v = s[1]; PS2_VU0J_SETI_K(x, v, f); s[2] = v; }
    f = av1_fn_002be0f8(a0, a1);
    { ps2_u128 v = s[2]; PS2_VU0J_SETI_K(y, v, f); s[3] = v; }
    f = av1_fn_002be0f8(a0, a1);
    { ps2_u128 v = s[3]; PS2_VU0J_SETI_K(z, v, f); s[0] = v; }
    av1_fn_002060c0(p + 0x2310, &s[0]);
}
