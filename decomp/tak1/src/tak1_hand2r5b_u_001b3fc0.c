#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_00151700(s32 a0);
extern ps2_u128 av1_fn_001c7180(s32 a0);
extern void av1_fn_001c48a8(s32 a0, s32 a1);

static __inline__ ps2_u128 mulT_1b3fc0(s32 a0, ps2_u128 v) {
    f32 *m = (f32 *)PS2_PTR(a0 + 0x50);
    f32 x;
    f32 y;
    f32 z;
    f32 r0;
    f32 r1;
    f32 r2;
    ps2_u128 q;
    PS2_MMI_W0_F(x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    r0 = x * m[0] + y * m[3] + z * m[6];
    r1 = x * m[1] + y * m[4] + z * m[7];
    r2 = x * m[2] + y * m[5] + z * m[8];
    PS2_MMI_PEXTLW_NV(q, r2, r0);
    PS2_MMI_PEXTLW_NV(q, r1, q);
    return q;
}

void func_001B3FC0(s32 *a0) {
    if (av1_fn_00151700(*a0 + 0x3e90) == 5 || av1_fn_00151700(*a0 + 0x3e90) == 6) {
        ps2_u128 v;
        f32 x = 0.0f;
        f32 z = 2.0f;
        f32 y = 4.0f;
        PS2_MMI_PEXTLW_NV(v, z, x);
        PS2_MMI_PEXTLW_NV(v, y, v);
        {
            s32 o = *a0;
            PS2_SQ(PS2_PTR(*(s32 *)PS2_PTR(o + 0x4494) + 0x80), mulT_1b3fc0(o, v));
        }
        {
            s32 o = *a0;
            s32 d = *(s32 *)PS2_PTR(o + 0x4494);
            PS2_SQ(PS2_PTR(d + 0x40), av1_fn_001c7180(o + 0x3e50));
        }
        {
            s32 e = *(s32 *)PS2_PTR(*a0 + 0x4494);
            s32 vt = *(s32 *)PS2_PTR(e + 0x30) + 0x60;
            PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 4))(e + *(s16 *)PS2_PTR(vt), 0);
        }
        av1_fn_001c48a8(*(s32 *)PS2_PTR(*a0 + 0x3e48), 0);
    }
}
