#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d348(s32 effect);
extern void av1_fn_002a2f48(s32 effect, s32 pos, const ps2_u128 *dir, s32 a3, s32 a4, s32 a5, f32 f0, f32 f1,
                            f32 f2, f32 f3, s32 a6, s32 a7, s32 a8);
extern s32 av1_fn_002be150(s32 ctx, s32 idx, u8 *is_temp);

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))

/* A float in the low word of a register, and back. */
static __inline__ ps2_u128 number(f32 v) { ps2_u128 q; PS2_FPU_MFC1_Q(q, v); return q; }
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
/* The same float, still in a general register: for looking at its bits. */
static __inline__ f32 word_x(ps2_u128 v) { f32 w; PS2_MMI_W0_MOVE_NV(w, v); return w; }
static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 by) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 vec_length(ps2_u128 v) {
    ps2_u128 one, squares;
    f32 length;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(one, one, acc, squares);
    PS2_VU0J_QMFC2(length, one);
    PS2_FPU_SQRT_S(length, length);
    return number(length);
}
static __inline__ u8 vec_normalize(ps2_u128 *v) {
    ps2_u128 length = vec_length(*v);
    if (division_overflows(1.0f, word_x(length))) return 0;
    *v = scaled(*v, 1.0f / lane_x(length));
    return 1;
}

/* Script call: starts an effect at the calling object, along its velocity if it moves. */
void func_00300878(s32 ctx, s32 idx) {
    u8 is_temp;
    ps2_u128 dir;
    s32 effect = av1_fn_002be150(ctx, idx, &is_temp);
    s32 self = S32AT(ctx, 0xc8);

    dir = *(ps2_u128 *)PS2_PTR(self + 0x80);
    if (vec_normalize(&dir)) {
        av1_fn_002a2f48(effect, self + 0x40, &dir, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    } else {
        av1_fn_002a2f48(effect, self + 0x40, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    }
    if (is_temp && effect != 0) av1_fn_0021d348(effect);
}
