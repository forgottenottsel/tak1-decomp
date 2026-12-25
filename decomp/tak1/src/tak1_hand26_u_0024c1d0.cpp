#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
struct Vector {
    ps2_u128 q;
    Vector() {}
    Vector(ps2_u128 v) { q = v; }
};
typedef struct {
    Vec3 center;              /* 0x00 */
    f32 half;                 /* 0x0c: half the length of an edge */
} Cube;

extern "C" {
/* Where a segment enters the cube, and where it leaves it; 0 when it misses. */
extern ps2_bool8 av1_fn_0024c3a0(const void *cube, ps2_u128 from, ps2_u128 to, void *hit, f32 margin);
extern ps2_bool8 av1_fn_0024c770(const void *cube, ps2_u128 from, ps2_u128 to, void *hit, f32 margin);
}

static inline Vector load(const Vec3 *at) { ps2_u128 q; PS2_MMI_LOAD_UNALIGNED(q, at); return q; }
static inline Vector vec_sub(Vector a, Vector b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a.q, b.q); return r; }
static inline Vector vec_abs(Vector v) { ps2_u128 r; PS2_VU0J_V2(abs, xyzw, r, v.q); return r; }
static inline f32 lane_x(Vector v) { f32 f; PS2_MMI_W0_F(f, v.q); return f; }
static inline f32 lane_y(Vector v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v.q); return f; }
static inline f32 lane_z(Vector v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v.q); return f; }
static inline bool contains(const Cube *cube, Vector point) {
    Vector far = vec_abs(vec_sub(point, load(&cube->center)));
    return lane_x(far) <= cube->half && lane_y(far) <= cube->half && lane_z(far) <= cube->half;
}

/* Cuts a segment off at the sides of a cube; returns whether any of it is inside. */
extern "C" bool func_0024C1D0(const Cube *cube, Vector *from, Vector *to) {
    bool from_inside = contains(cube, *from), to_inside = contains(cube, *to);
    Vector hit;
    if (from_inside && to_inside) return true;
    if (!from_inside) {
        bool missed = !av1_fn_0024c3a0(cube, from->q, to->q, &hit, -0.01f);
        if (missed) return false;
        *from = hit;
    }
    if (!to_inside) {
        bool missed = !av1_fn_0024c770(cube, from->q, to->q, &hit, -0.01f);
        if (missed) return false;
        *to = hit;
    }
    return true;
}
