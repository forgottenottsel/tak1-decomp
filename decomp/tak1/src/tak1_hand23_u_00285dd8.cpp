#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_00286568(s32 color, void *paint);
extern void av1_fn_00251538(const void *from, const void *to, const void *paint);
extern s32 av1_fn_00331850(const void *matrix, void *inverse);
void func_00285DD8(ps2_u128 a, ps2_u128 b, ps2_u128 c, s32 color, f32 border, f32 most);
}

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 plus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 opposite(ps2_u128 v) { ps2_u128 r; PS2_VU0J_V3_VF0(sub, xyzw, r, v); return r; }
static __inline__ ps2_u128 scale(ps2_u128 v, f32 by) { ps2_u128 s, r; PS2_VU0J_QMTC2(s, by); PS2_VU0J_VBC(mul, x, xyzw, r, v, s); return r; }
static __inline__ ps2_u128 cross(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_OPMULA_H(acc, a, b);
    PS2_VU0J_OPMSUB_H(r, b, a, acc);
    return r;
}
static __inline__ f32 square_root(f32 v) { f32 r; PS2_FPU_SQRT_S(r, v); return r; }
static __inline__ f32 squared(ps2_u128 v) {
    ps2_u128 one, sq, sum;
    f32 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_V3(mul, xyzw, sq, v, v);
    PS2_VU0J_ONE(one);
    PS2_VU0J_ADDAY_H(acc, sq);
    PS2_VU0J_MADDZ_H(sum, one, acc, sq);
    PS2_MMI_W0_F(r, sum);
    return r;
}
static __inline__ f32 length(ps2_u128 v) {
    f32 r;
    s32 bits;
    PS2_FPU_MFC1(bits, square_root(squared(v)));
    PS2_FPU_MTC1(r, bits);
    return r;
}
static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
static __inline__ bool division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return true;
}

typedef struct {
    u8 r, g, b, a;
} Color;

static __inline__ ps2_u128 direction(ps2_u128 v) { return scale(v, 1.0f / length(v)); }
/* Three axes, stored lane by lane: all x, all y, all z. */
typedef struct {
    f32 m[9];
} Matrix;

static __inline__ void set_axis(Matrix *to, s32 column, ps2_u128 v) {
    PS2_MMI_SW_W0(&to->m[column], v);
    to->m[column + 3] = lane_y(v);
    to->m[column + 6] = lane_z(v);
}
static __inline__ ps2_u128 turned(const f32 *m, ps2_u128 v) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vector(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

/* Draws a triangle, a smaller one inside it, and the lines that join their corners. `border` is the distance between
 * their sides, `most` the largest part of the inscribed circle's radius that it may take up. */
void func_00285DD8(ps2_u128 a, ps2_u128 b, ps2_u128 c, s32 color, f32 border, f32 most) {
    Color paint;
    Matrix axes, inverse;
    ps2_u128 inner_a, inner_b, inner_c;
    ps2_u128 ab, bc, ca, ab_way, bc_way, ca_way, across, normal, offset;
    f32 ab_length, bc_length, ca_length, radius;

    av1_fn_00286568(color, &paint);
    ab = minus(b, a);
    bc = minus(c, b);
    ca = minus(a, c);
    ab_length = length(ab);
    bc_length = length(bc);
    ca_length = length(ca);
    if (division_overflows(1.0f, ab_length) || division_overflows(1.0f, bc_length) || division_overflows(1.0f, ca_length)) {
        av1_fn_00251538(&a, &b, &paint);
        av1_fn_00251538(&b, &c, &paint);
        av1_fn_00251538(&c, &a, &paint);
        return;
    }
    radius = square_root((bc_length + ca_length - ab_length) * (ca_length + ab_length - bc_length) * (ab_length + bc_length - ca_length) / (ab_length + bc_length + ca_length)) * 0.5f;
    ab_way = scale(ab, 1.0f / ab_length);
    bc_way = scale(bc, 1.0f / bc_length);
    ca_way = scale(ca, 1.0f / ca_length);
    if (most <= 0.0f) radius = 0.0f;
    else if (most < 1.0f) radius *= most;
    if (border < radius) offset = vector(0.0f, border, 0.0f);
    else offset = vector(0.0f, radius, 0.0f);

    /* the two longest sides give the best normal */
    if (ab_length < bc_length) {
        if (ab_length < ca_length) across = cross(ca_way, opposite(bc_way));
        else across = cross(bc_way, opposite(ab_way));
    } else {
        if (bc_length < ca_length) across = cross(ab_way, opposite(ca_way));
        else across = cross(bc_way, opposite(ab_way));
    }
    normal = direction(across);
    set_axis(&axes, 2, normal);
    set_axis(&axes, 0, plus(ab_way, ca_way));
    set_axis(&axes, 1, cross(normal, ab_way));
    if (av1_fn_00331850(&axes, &inverse)) inner_a = plus(a, turned(inverse.m, offset));
    else inner_a = a;
    set_axis(&axes, 0, plus(bc_way, ab_way));
    set_axis(&axes, 1, cross(normal, bc_way));
    if (av1_fn_00331850(&axes, &inverse)) inner_b = plus(b, turned(inverse.m, offset));
    else inner_b = b;
    set_axis(&axes, 0, plus(ca_way, bc_way));
    set_axis(&axes, 1, cross(normal, ca_way));
    if (av1_fn_00331850(&axes, &inverse)) inner_c = plus(c, turned(inverse.m, offset));
    else inner_c = c;

    av1_fn_00251538(&a, &inner_a, &paint);
    av1_fn_00251538(&b, &inner_b, &paint);
    av1_fn_00251538(&c, &inner_c, &paint);
    av1_fn_00251538(&inner_a, &inner_b, &paint);
    av1_fn_00251538(&inner_b, &inner_c, &paint);
    av1_fn_00251538(&inner_c, &inner_a, &paint);
}
