#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *av1_fn_002be098(u8 *a0, s32 a1);
extern void av1_fn_002bdfe0(u8 *a0, s32 a1, f32 f0);

typedef union {
    s32 i;
    f32 f;
} IF_309b48;

static __inline__ f32 dist2_309b48(u8 *o, u8 *s) {
    IF_309b48 r;
    PS2_VU0_TOK(t);
    t = PS2_ADDR(o);
    PS2_VU0_LQC2_T(t, vf1, 0x40, o);
    PS2_VU0_LQC2_T(t, vf2, 0x40, s);
    PS2_VU0_V3_T(t, sub, xyzw, vf1, vf1, vf2);
    PS2_VU0_V3_T(t, mul, xyzw, vf1, vf1, vf1);
    PS2_VU0_VBC_T(t, add, z, x, vf1, vf1, vf1);
    PS2_VU0_QMFC2_T(t, t, vf1);
    r.i = t;
    return r.f;
}

void func_00309B48(u8 *self, s32 a1) {
    u8 *o = av1_fn_002be098(self, a1);
    av1_fn_002bdfe0(self, a1, dist2_309b48(o, (u8 *)PS2_PTR(*(s32 *)(self + 0xc8))));
}
