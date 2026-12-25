#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c1950(ps2_u128 pos);
extern void av1_fn_00186510(s32 self, f32 dt);
extern s32 av1_fn_00187cc8(s32 self);
extern f32 av1_fn_002c5f90(u8 *rng, f32 lo, f32 hi);
extern s32 av1_fn_00186128(s32 self);
extern void av1_fn_00329e40(s32 self, void *target, f32 turn, f32 a);
extern void av1_fn_001847e8(s32 self, s32 state);
extern ps2_u128 av1_fn_00186e50(s32 self, f32 t);
extern u8 av1_g_0042cdf0[8];

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))
#define F32AT(p, off) (*(f32 *)PS2_PTR((p) + (off)))
#define QAT(p, off) (*(ps2_u128 *)PS2_PTR((p) + (off)))

/* Dot product of two vectors (x, y, z), returned as float bits. */
static __inline__ s32 vec_dot(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 dot;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, *a, *b);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(dot, one);
    return dot;
}

static __inline__ ps2_u128 vec_sub(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, *a, *b);
    return r;
}

/* Attack state of a creature: turns towards its target, now and then picks a new move, and leaves the
 * state when the target is lost, too far away, or once the creature has gone past its goal. */
void func_00186BC8(s32 self, f32 dt) {
    ps2_u128 target_pos;
    f32 zero;
    s32 target = av1_fn_001c1950(QAT(self, 0x40));

    av1_fn_00186510(self, dt);
    if (av1_fn_00187cc8(self) != 0) {
        av1_fn_001847e8(self, -1);
        return;
    }
    if (S32AT(self, 0x7c8) == 0 && F32AT(self, 0x7f0) <= 0.0f) {
        F32AT(self, 0x7f0) = 1.0f;
        if (av1_fn_002c5f90(av1_g_0042cdf0, 0.0f, 1.0f) < 0.2f && av1_fn_00186128(self) != 0) return;
    }
    target_pos = QAT(target, 0x40);
    zero = 0.0f;
    av1_fn_00329e40(self, &target_pos, 3.14159f, zero);
    if (F32AT(self, 0x7cc) > F32AT(self, 0x7b8)) {
        av1_fn_001847e8(self, -1);
        return;
    }
    if (F32AT(self, 0x7d0) > F32AT(self, 0x7c0)) {
        ps2_u128 aim = av1_fn_00186e50(self, F32AT(self, 0x824));
        ps2_u128 to_aim = vec_sub(&aim, &QAT(self, 0x40));
        ps2_u128 to_goal = vec_sub(&QAT(self, 0x840), &QAT(self, 0x40));
        f32 dot;
        PS2_VU0J_SETI_K(y, to_goal, zero);
        PS2_FPU_MTC1(dot, vec_dot(&to_aim, &to_goal));
        if (dot < zero) av1_fn_001847e8(self, 4);
    }
}
