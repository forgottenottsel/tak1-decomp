#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001b95d8(s32 creature, ps2_u128 goal, f32 speed);
extern s32 av1_fn_002be098(s32 ctx, s32 idx);
extern void av1_fn_0030e338(s32 player, const ps2_u128 *goal, f32 speed);
extern s32 av1_g_0042c850[2]; /* class id, mask */
extern s32 av1_g_0042c860[2];

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))
#define QAT(p, off) (*(ps2_u128 *)PS2_PTR((p) + (off)))
#define IS_A(obj, cls) ((S32AT(obj, 0) & (cls)[1]) == (cls)[0])

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* Third row of a 3x3 matrix: the forward direction. */
static __inline__ ps2_u128 mat3_forward(const f32 *m) { return vec_make(m[6], m[7], m[8]); }

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 k;
    ps2_u128 r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

/* Script call: sends the target 5 units ahead, in the direction the calling object faces. */
void func_0016A2C0(s32 ctx, s32 idx) {
    s32 target = av1_fn_002be098(ctx, idx);
    if (IS_A(target, av1_g_0042c850) || IS_A(target, av1_g_0042c860)) {
        ps2_u128 goal = mat3_forward((const f32 *)PS2_PTR(S32AT(ctx, 0xc8) + 0x50));
        goal = vec_scale(goal, 5.0f);
        goal = vec_add(goal, QAT(target, 0x40));
        if (IS_A(target, av1_g_0042c850)) av1_fn_0030e338(target, &goal, 3.0f);
        else av1_fn_001b95d8(target, goal, 3.0f);
    }
}
