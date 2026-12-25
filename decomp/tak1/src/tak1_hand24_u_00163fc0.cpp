#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;
extern f32 av1_g_0042b860;
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern s32 av1_fn_002be098(s32 script, s32 args);
}

typedef struct { u8 pad00[0xc8]; s32 actor; } Script;
typedef struct { s16 delta; s16 index; s32 fn; } Method;
typedef struct { u8 pad00[0x60]; Method hit; } HandlerTable;   /* 0x60 */
typedef struct { u8 pad00[4]; s32 table; } Handler;
typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;   /* 0x040 */
    u8 pad050[0x30];
    ps2_u128 velocity;   /* 0x080 */
    u8 pad090[0x230];
    ps2_u128 rotation;   /* 0x2c0 */
    u8 pad2d0[0x5c];
    s32 current;         /* 0x32c */
    u8 pad330[0xfc];
    s32 handlers[4];     /* 0x42c */
} Actor;

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}
static __inline__ f32 to_radians(f32 degrees) { return av1_g_0042b860 * degrees; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_between(ps2_u128 from, ps2_u128 to) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, to, from); return r; }
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 amount) { ps2_u128 f; ps2_u128 r; PS2_VU0J_QMTC2(f, amount); PS2_VU0J_VBC(mul, x, xyzw, r, v, f); return r; }
static __inline__ f32 sub_x(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_VBC(sub, x, x, d, a, b); return vec_x(d); }
static __inline__ f32 sub_z(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_VBC(sub, z, z, d, a, b); return vec_z(d); }

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 as_float(s32 bits) {
    f32 f;
    PS2_BITS_F32(f, bits);
    return f;
}
static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ bool cannot_divide(f32 n, f32 d) {
    u32 e = exponent(d);
    if (e != 0) return !(exponent(n) < e + 0x7f);
    return true;
}
/* Makes *v a unit vector, unless it is too short. */
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!cannot_divide(1.0f, as_float(length))) *v = vec_scale(*v, 1.0f / as_float(length));
}

/* True when the vector has a horizontal part. */
static __inline__ bool is_moving(ps2_u128 velocity) { return vec_x(velocity) != 0.0f || vec_z(velocity) != 0.0f; }

static __inline__ f32 vu_x(ps2_u128 v) { f32 f; PS2_VU0J_QMFC2(f, v); return f; }

/* Rotation about y, moved up or down by an angle. */
static __inline__ ps2_u128 yaw_plus(f32 angle, ps2_u128 rotation) {
    ps2_u128 a;
    PS2_VU0J_QMTC2(a, angle);
    PS2_VU0J_VBC(add, y, x, a, a, rotation);
    return a;
}
static __inline__ ps2_u128 yaw_minus(ps2_u128 rotation, f32 angle) {
    ps2_u128 a;
    ps2_u128 r;
    PS2_VU0J_QMTC2(a, angle);
    PS2_VU0J_VBC(sub, x, y, r, rotation, a);
    PS2_VU0J_VBC_VF0(add, y, x, r, r);
    return r;
}
static __inline__ f32 vu_sin(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0x88, angle);
    return r;
}
static __inline__ f32 vu_cos(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0xb0, angle);
    return r;
}

/* Script command: a moving actor hits the target, pushing it away; from in front, the push goes 45 degrees to the side. */
extern "C" void func_00163FC0(s32 script, s32 args) {
    const Actor *target = (const Actor *)PS2_PTR(av1_fn_002be098(script, args));
    const Actor *actor = (const Actor *)PS2_PTR(((const Script *)PS2_PTR(script))->actor);

    if (is_moving(actor->velocity)) {
        ps2_u128 push = vec_between(target->position, actor->position);
        f32 facing;
        f32 heading;
        f32 limit;
        s32 handler;
        const Method *hit;

        vec_normalize(&push);
        heading = av1_fn_0037cdc8(sub_x(target->position, actor->position), sub_z(target->position, actor->position));
        facing = wrap_angle(vec_y(actor->rotation) - heading);
        limit = to_radians(45.0f);
        if (__builtin_fabsf(facing) < limit) {
            f32 yaw;
            f32 x;
            f32 z;
            if (facing < 0.0f) yaw = vu_x(yaw_plus(limit, actor->rotation));
            else yaw = vu_x(yaw_minus(actor->rotation, limit));
            x = -vu_sin(yaw);
            z = -vu_cos(yaw);
            push = vec_make(x, 0.0f, z);
        }
        handler = target->handlers[target->current];
        hit = &((const HandlerTable *)PS2_PTR(((const Handler *)PS2_PTR(handler))->table))->hit;
        PS2_CALLFN(void, (s32, ps2_u128, ps2_u128, s32, s32, s32, f32, f32), hit->fn)(
            handler + hit->delta, actor->position, push, 0x14, -1, 1, 6.0f, 0.0f);
    }
}
