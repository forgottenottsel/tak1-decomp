#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002293f8(s32 o, ps2_u128 *out);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern s32 av1_gp_0042820c;

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    return d;
}

static __inline__ f32 vec_x(ps2_u128 v) {
    f32 r;
    PS2_MMI_W0_F(r, v);
    return r;
}

static __inline__ f32 vec_z(ps2_u128 v) {
    f32 r;
    PS2_MMI_PEXTUW_Z_W2_NV(r, v);
    return r;
}

static __inline__ f32 vec_y(ps2_u128 v) {
    f32 r;
    PS2_MMI_PROT3W_W1_NV(r, v);
    return r;
}

/* Length of a vector on the ground (x and z), returned as float bits. */
static __inline__ s32 ground_len(ps2_u128 v) {
    ps2_u128 d;
    s32 dot;
    f32 sq;
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_VBC(add, z, x, d, d, d);
    PS2_VU0J_QMFC2(dot, d);
    PS2_FPU_MTC1(sq, dot);
    return ((union { f32 f; s32 i; }){__builtin_sqrtf(sq)}).i;
}

typedef struct Look_228f80 {
    u8 pad00[48];
    f32 yaw;        /* 0x30 */
    f32 pitch;      /* 0x34 */
    f32 max_pitch;  /* 0x38 */
    f32 min_pitch;  /* 0x3c */
} Look_228f80;

/* Points the look angles from the object's eye to the player, keeping the pitch in range. */
void func_00228F80(s32 a0) {
    Look_228f80 *o = (Look_228f80 *)PS2_PTR(a0);
    ps2_u128 eye;
    ps2_u128 d;
    f32 len;
    av1_fn_002293f8(a0, &eye);
    d = vec_sub(*(ps2_u128 *)PS2_PTR(av1_gp_0042820c + 64), eye);
    o->yaw = av1_fn_0037cdc8(vec_x(d), vec_z(d));
    PS2_FPU_MTC1(len, ground_len(d));
    o->pitch = av1_fn_0037cdc8(vec_y(d), len);
    if (o->pitch < o->max_pitch) o->pitch = o->max_pitch;
    if (o->pitch > o->min_pitch) o->pitch = o->min_pitch;
}
