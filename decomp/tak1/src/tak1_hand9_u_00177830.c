#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042ad84;
extern s32 av1_g_0042c820;
extern s32 av1_g_0042c824;
extern s32 av1_gp_00421f38;
extern void av1_fn_002bdfe0(s32 thread, s32 stack, f32 value);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

static __inline__ s32 next_node(s32 list, s32 node) {
    if (node != 0) return S32AT(node, 0x14);
    return S32AT(list, 0x2c);
}

static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ f32 distance_squared(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 one, d;
    PS2_VU0J_ACC(acc);
    s32 bits;
    f32 sum;
    PS2_VU0J_V3(sub, xyzw, d, *a, *b);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(d, one, acc, d);
    PS2_VU0J_QMFC2(bits, d);
    PS2_FPU_MTC1(sum, bits);
    return sum;
}

/* x lane times a factor. */
static __inline__ f32 scaled_x(ps2_u128 v, f32 factor) {
    ps2_u128 k;
    f32 x;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, x, k, v, k);
    PS2_VU0J_QMFC2(x, k);
    return x;
}

/* y lane plus an offset. */
static __inline__ f32 raised_y(ps2_u128 v, f32 offset) {
    ps2_u128 k;
    f32 y;
    PS2_VU0J_QMTC2(k, offset);
    PS2_VU0J_VBC(add, y, x, k, k, v);
    PS2_VU0J_QMFC2(y, k);
    return y;
}

/* Script op: pushes a camera point for the player and the nearest object of kind 0x57. */
void func_00177830(s32 thread, s32 stack) {
    s32 player = S32AT(av1_gp_00421f38, 0x254) != 0 ? S32AT(av1_gp_00421f38, 0x24c) : 0;
    s32 nearest = 0;
    f32 best = 1e20f;
    ps2_u128 from = QAT(player, 0x40);
    s32 node;
    f32 x, y, z;

    for (node = next_node(av1_g_0042ad84, 0); node != 0; node = next_node(av1_g_0042ad84, node)) {
        s32 obj = S32AT(node, 0);
        if ((S32AT(obj, 0) & av1_g_0042c824) == av1_g_0042c820 && S32AT(obj, 0x268) == 0x57) {
            f32 distance = distance_squared(&QAT(obj, 0x40), &from);
            if (distance < best) {
                best = distance;
                nearest = obj;
            }
        }
    }
    {
        ps2_u128 to = QAT(nearest, 0x40);
        f32 from_z = vec_z(from);
        x = scaled_x(to, 0.7f);
        y = raised_y(to, 2.0f);
        PS2_FPU_MIN_S(z, vec_z(to), from_z);
        z -= 8.0f;
    }
    av1_fn_002bdfe0(thread, stack, x);
    av1_fn_002bdfe0(thread, stack, y);
    av1_fn_002bdfe0(thread, stack, z);
}
