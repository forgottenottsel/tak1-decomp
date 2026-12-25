#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 side[3], up[3], ahead[3]; } Axes;

typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;   /* 0x40 */
    Axes axes;           /* 0x50 */
} Actor;

extern "C" {
extern s32 av1_fn_002be098(s32 script, s32 stack);             /* pops an address */
extern void av1_fn_002bdf98(s32 script, s32 stack, s32 value); /* pushes a number */
}

static __inline__ ps2_u128 number(f32 x) { ps2_u128 q; PS2_FPU_MFC1_Q(q, x); return q; }
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_V3(sub, xyzw, d, a, b); return d; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 times(ps2_u128 v, f32 by) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, product, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, product, a, b);
    PS2_VU0J_ADDAY_H(acc, product);
    PS2_VU0J_MADDZ_H(sum, one, acc, product);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
static __inline__ f32 length(ps2_u128 v) { f32 root; PS2_FPU_SQRT_S(root, dot(v, v)); return lane_x(number(root)); }

static __inline__ ps2_u128 ahead_of(const Axes *axes) { return vector(axes->ahead[0], axes->ahead[1], axes->ahead[2]); }

/* Script function: does an actor look straight at another one? */
extern "C" void func_001813D0(s32 script, s32 stack) {
    const Actor *self = (const Actor *)PS2_PTR(av1_fn_002be098(script, stack));
    const Actor *other = (const Actor *)PS2_PTR(av1_fn_002be098(script, stack));
    ps2_u128 way = minus(other->position, self->position);
    ps2_u128 ahead = ahead_of(&self->axes);
    way = times(way, 1.0f / length(way));
    s32 facing = 0;
    if (dot(way, ahead) > 0.97f) facing = 1;
    av1_fn_002bdf98(script, stack, facing);
}
