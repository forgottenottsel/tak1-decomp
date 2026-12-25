/* Built with -fno-regmove, as its neighbour 0x1b2fe8: both are exact only with it, and no promoted function between
 * 0x1acec8 and 0x1be8b0 breaks with it. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 q; } Number; /* the game's own number: an f32 in the low lane of a quadword */
typedef struct { f32 m[3][3]; } Matrix3;
typedef struct { u8 pad00[0x40]; ps2_u128 position; Matrix3 rotation; } Target;
typedef struct {
    u8 pad000[0x10];
    s32 target;        /* 0x010 */
    u8 pad014[0x1c];
    ps2_u128 position; /* 0x030 */
    u8 pad040[0x1b0];
    u8 is_turning;     /* 0x1f0 */
} Camera;

extern f32 av1_g_0042b840;                /* pi */
extern f32 av1_fn_0037cbc8(f32 x);        /* acosf */
extern void av1_fn_001b1bb0(void *self, f32 angle, f32 time);

static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(sub, xyzw, a, a, b); return a; }

static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, products, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, b, a);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    PS2_MMI_W0_F(r, sum);
    return r;
}
static __inline__ Number vec_length(ps2_u128 v) {
    f32 length;
    Number n;
    PS2_FPU_SQRT_S(length, dot(v, v));
    PS2_FPU_MFC1_Q(n.q, length);
    return n;
}
static __inline__ f32 value(Number n) { f32 f; PS2_MMI_W0_F(f, n.q); return f; }

static __inline__ void scale(ps2_u128 *v, f32 by) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, by);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, q);
}
static __inline__ void normalize(ps2_u128 *v) { scale(v, 1.0f / value(vec_length(*v))); }

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 row_z(const Matrix3 *m) {
    f32 x = m->m[2][0], y = m->m[2][1], z = m->m[2][2];
    return vector(x, y, z);
}
static __inline__ ps2_u128 row_x(const Matrix3 *m) {
    f32 x = m->m[0][0], y = m->m[0][1], z = m->m[0][2];
    return vector(x, y, z);
}
static __inline__ void set_y(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }
static __inline__ void flatten(ps2_u128 *v) { set_y(v, 0.0f); }

static __inline__ f32 unit_clamp(f32 x) {
    if (1.0f < x) x = 1.0f;
    if (x < -1.0f) x = -1.0f;
    return x;
}
static __inline__ f32 arc_cosine(f32 x) {
    if (x < -1.0f) x = -1.0f;
    if (1.0f < x) x = 1.0f;
    return av1_fn_0037cbc8(x);
}

/* Starts turning the camera round to the back of its target, the short way, within one second. */
void func_001B2620(Camera *self) {
    const Target *target = (const Target *)PS2_PTR(self->target);
    ps2_u128 offset = minus(self->position, target->position);
    ps2_u128 ahead = row_z(&target->rotation);
    ps2_u128 side;
    f32 along;
    f32 across;
    f32 angle;

    flatten(&offset);
    normalize(&offset);
    flatten(&ahead);
    normalize(&ahead);
    along = dot(ahead, offset);
    side = row_x(&target->rotation);
    flatten(&side);
    across = dot(side, offset);
    angle = av1_g_0042b840 - arc_cosine(unit_clamp(along));
    if (across < 0.0f) angle = -angle;
    av1_fn_001b1bb0(self, angle, 1.0f);
    self->is_turning = 1;
}
