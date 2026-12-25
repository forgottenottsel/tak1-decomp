#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 v; f32 w; } Quaternion;

static __inline__ void set(Vec3 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}
static __inline__ const Vec3 *multiply(Vec3 *r, const Vec3 *a, const Vec3 *b) {
    set(r, a->x * b->x, a->y * b->y, a->z * b->z);
    return r;
}
static __inline__ f32 sum(const Vec3 *v) { return v->x + v->y + v->z; }
static __inline__ f32 dot(const Quaternion *a, const Quaternion *b) {
    Vec3 products;
    return sum(multiply(&products, &a->v, &b->v)) + a->w * b->w;
}
/* A vector as the game hands it around: by value, through its copy constructor. */
struct Vector {
    ps2_u128 q;
    Vector(ps2_u128 from) { q = from; }
    Vector(const Vector &from) { q = from.q; }
};
static __inline__ Vector normalise(Quaternion *q) {
    ps2_u128 v = PS2_LQ(q), one, squares;
    PS2_VU0J_ONE(one);
    PS2_VU0J_SQR(squares, v);
    PS2_VU0J_DOT4_TAIL(squares, one);
    PS2_VU0J_MUL_RSQRT(squares, v, squares);
    PS2_SQ(q, squares);
    return squares;
}
/* Reads a vector that need not be aligned. */
static __inline__ ps2_u128 load(const Vec3 *v) {
    ps2_u128 low;
    PS2_MMI_LOAD_UNALIGNED(low, v);
    return low;
}
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ void set_yz(Vec3 *to, f32 y, f32 z) {
    to->y = y;
    to->z = z;
}
static __inline__ Vec3 store(Vec3 *to, ps2_u128 v) {
    PS2_MMI_SW_W0(&to->x, v);
    set_yz(to, lane_y(v), lane_z(v));
    return *to;
}
static __inline__ ps2_u128 negated(const Vec3 *v) {
    Vec3 r;
    set(&r, -v->x, -v->y, -v->z);
    return load(&r);
}
static __inline__ ps2_u128 scaled_down(const Vec3 *v, f32 by) {
    Vec3 r;
    set(&r, v->x * by, v->y * by, v->z * by);
    return load(&r);
}
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 by) {
    ps2_u128 scale;
    PS2_VU0J_QMTC2(scale, by);
    PS2_VU0J_VBCK(mul, x, xyzw, scale, v, scale);
    return scale;
}
static __inline__ ps2_u128 sum4(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }

/* Blends two rotations the short way round; both are normalised in place first. */
extern "C" void func_00333888(Quaternion *from, Quaternion *to, Quaternion *out, f32 amount) {
    ps2_u128 end;
    f32 end_w, rest;

    normalise(from);
    normalise(to);
    if (dot(from, to) < 0.0f) {
        end = negated(&to->v);
        end_w = -to->w;
    } else {
        end = load(&to->v);
        end_w = to->w;
    }
    rest = 1.0f - amount;
    store(&out->v, sum4(scaled_down(&from->v, rest), scaled(end, amount)));
    out->w = rest * from->w + amount * end_w;
}
