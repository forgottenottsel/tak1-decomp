#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0xc8]; s32 actor; } Script;
typedef struct { u8 pad00[0x40]; ps2_u128 position; } Actor;

extern "C" {
extern f32 av1_g_0042b848; /* half pi */
extern f32 av1_fn_002be0f8(s32 script, s32 stack);             /* pops a number */
extern void av1_fn_002bdfe0(s32 script, s32 stack, f32 value); /* pushes a number */
}

static __inline__ ps2_u128 with_x(ps2_u128 v, f32 x) { PS2_VU0J_SETI_K(x, v, x); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 z) { PS2_VU0J_SETI_K(z, v, z); return v; }
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_V3(sub, xyzw, d, a, b); return d; }
static __inline__ ps2_u128 number(f32 x) { ps2_u128 q; PS2_FPU_MFC1_Q(q, x); return q; }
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
static __inline__ f32 square_root(f32 x) { f32 root; PS2_FPU_SQRT_S(root, x); return root; }
static __inline__ f32 length(ps2_u128 v) { return lane_x(number(square_root(dot(v, v)))); }
static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }
/* A vector in a general register, where its lanes can be read. */
static __inline__ ps2_u128 general(ps2_u128 v) { ps2_u128 q; PS2_VU0J_QMFC2(q, v); return q; }

/* Script function: how far a wave around a point moves the actor. The wave gets weaker further out. */
extern "C" void func_00160CB0(s32 script, s32 stack) {
    const Actor *actor = (const Actor *)PS2_PTR(((const Script *)PS2_PTR(script))->actor);
    f32 wavelength = av1_fn_002be0f8(script, stack);
    f32 strength = av1_fn_002be0f8(script, stack);
    ps2_u128 unset;
#if !defined(__mips__)
    unset = PS2_U128_ZERO;
#endif
    ps2_u128 point_x = with_x(unset, av1_fn_002be0f8(script, stack));
    ps2_u128 point_xy = with_y(point_x, av1_fn_002be0f8(script, stack));
    /* The last pop completes the point; from it, the way to the actor, without its height. */
    ps2_u128 way = with_z(point_xy, av1_fn_002be0f8(script, stack));
    way = minus(actor->position, way);
    way = with_y(way, 0.0f);
    f32 distance = length(way);
    if (distance > 1.0f) strength /= square_root(distance);
    f32 angle = distance / wavelength * av1_g_0042b848;
    strength += 1.0f;
    f32 x = lane_x(way) / distance * strength;
    f32 z = lane_z(way) / distance * strength;
    f32 wave = sine(angle);
    f32 y = strength * cosine(angle) + 1.0f;
    x *= wave;
    z *= wave;
    ps2_u128 push;
#if !defined(__mips__)
    push = PS2_U128_ZERO;
#endif
    push = with_x(push, x);
    push = with_z(push, z);
    push = with_y(push, y);
    push = general(push);
    av1_fn_002bdfe0(script, stack, lane_x(push));
    av1_fn_002bdfe0(script, stack, lane_y(push));
    av1_fn_002bdfe0(script, stack, lane_z(push));
}
