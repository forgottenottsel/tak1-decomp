#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z, w; } Lanes;
typedef struct {
    ps2_u128 right, up;
    union { ps2_u128 forward; Lanes forward_lanes; };
    ps2_u128 position;
} Matrix;
typedef struct { u8 pad00[0x10]; Matrix place; } Object;
struct Vector {
    ps2_u128 q;
    Vector() {}
    Vector(ps2_u128 from) { q = from; }
    operator ps2_u128() const { return q; }
};
typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;    /* 0x40 */
    u8 pad50[0x10];
    f32 heading;          /* 0x60: angle about the y axis */
} World;

extern "C" {
extern s32 av1_gp_00421f38;
extern u8 av1_g_0042cf10[];
extern u8 av1_g_00444350[];
extern s32 av1_fn_0030bb68(void *followed);                 /* id of the followed object */
extern s32 av1_fn_002c4db0(void *scene, s32 id, s32 a2);    /* object of an id */
extern f32 av1_fn_0037cbc8(f32 cosine);                     /* acosf */
}

#define WORLD ((World *)PS2_PTR(av1_gp_00421f38))

static inline ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static inline void set_y(Vector *v, f32 y) { ps2_u128 moved = v->q; PS2_VU0J_SETI_K(y, moved, y); v->q = moved; }
static inline ps2_u128 forward_of(const Matrix *from) {
    return vector(from->forward_lanes.x, from->forward_lanes.y, from->forward_lanes.z);
}
/* A number kept in a general register, as this compiler keeps the result of a vector function. */
typedef ps2_u128 Number;
static inline Number number(f32 value) { Number n; PS2_FPU_MFC1_Q(n, value); return n; }
static inline f32 value_of(Number n) { f32 r; PS2_MMI_W0_F(r, n); return r; }
static inline f32 root(f32 f) { PS2_FPU_SQRT_S(f, f); return f; }
/* The dot product, in the x of the result. */
static inline ps2_u128 dot_product(const Vector &a, const Vector &b) {
    ps2_u128 one, d, sum;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, a.q, b.q);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(sum, one, acc, d);
    return sum;
}
static inline f32 dot(const Vector &a, const Vector &b) { return value_of(dot_product(a, b)); }
static inline Vector times(const Vector &v, f32 by) {
    ps2_u128 scaled;
    PS2_VU0J_QMTC2(scaled, by);
    PS2_VU0J_VBC(mul, x, xyzw, scaled, v.q, scaled);
    return scaled;
}
static inline Number length(const Vector &v) { return number(root(dot(v, v))); }
static inline Vector normalized(const Vector &v) {
    return times(v, 1.0f / value_of(length(v)));
}
static inline ps2_u128 transformed(Vector point, const Matrix *by) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT_H(r, point.q, by->right, by->up, by->forward, by->position);
    return r;
}
static inline f32 clamp(f32 v, f32 low, f32 high) {
    if (v < low) v = low;
    if (high < v) v = high;
    return v;
}

/* Copies the followed object's position into the world, with its heading: the angle between its forward direction, laid
 * flat, and the z axis. */
extern "C" void func_00153EA0(void) {
    s32 id = av1_fn_0030bb68(av1_g_0042cf10);
    if (id != 0) {
        const Object *followed = (const Object *)PS2_PTR(av1_fn_002c4db0(av1_g_00444350, id, 0));
        if (followed != 0) {
            const Matrix *place = &followed->place;
            ps2_u128 position = transformed(vector(0.0f, 0.0f, 0.0f), place);
            Vector forward = forward_of(place);
            set_y(&forward, 0.0f);
            Vector ahead = vector(0.0f, 0.0f, 1.0f);
            if (dot(forward, forward) < 1e-05f) forward = vector(0.0f, 0.0f, 1.0f);
            World *world = WORLD;
            world->position = position;
            forward = normalized(forward);
            world->heading = av1_fn_0037cbc8(clamp(dot(forward, ahead), -1.0f, 1.0f));
            if (value_of(forward) < 0.0f) WORLD->heading = -WORLD->heading;
        }
    }
}
