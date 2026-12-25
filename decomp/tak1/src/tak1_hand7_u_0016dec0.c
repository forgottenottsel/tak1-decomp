#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 ctx, s32 idx);
extern s32 av1_gp_00421f38;
extern void av1_fn_001baba8(s32 target, ps2_u128 pos, f32 value);

#define W_16dec0(p, o) (*(s32 *)PS2_PTR((p) + (o)))

/* The manager's current object, or 0 when it has none. */
static __inline__ s32 current_16dec0(s32 mgr) {
    s32 obj = 0;
    if (W_16dec0(mgr, 0x254) != 0) obj = W_16dec0(mgr, 0x24c);
    return obj;
}

/* Script command: pops a value and a z, y, x position, and passes both to the current object. */
void func_0016DEC0(s32 self, s32 idx) {
    ps2_u128 step[3];
    s32 obj = current_16dec0(av1_gp_00421f38);
    f32 value = av1_fn_002be0f8(self, idx);
    f32 c = av1_fn_002be0f8(self, idx);
#if !defined(__mips__)
    step[0] = PS2_U128_ZERO;
#endif
    { ps2_u128 v = step[0]; PS2_VU0J_SETI_K(z, v, c); step[1] = v; }
    c = av1_fn_002be0f8(self, idx);
    { ps2_u128 v = step[1]; PS2_VU0J_SETI_K(y, v, c); step[2] = v; }
    c = av1_fn_002be0f8(self, idx);
    { ps2_u128 v = step[2]; PS2_VU0J_SETI_K(x, v, c); av1_fn_001baba8(obj, v, value); }
}
