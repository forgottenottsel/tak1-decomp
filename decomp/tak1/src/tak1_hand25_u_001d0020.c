#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* gcc numbers saved values by a hash that includes the line of each VU0 macro and the path of the file. With clear() and
   the ONE in vec_square_sum() 28 lines apart, the stack slots do not depend on the path. */

#define PROBES 7
#define NOTHING 5000.0f

typedef struct { ps2_u128 q; } Number;
typedef union { ps2_u128 q; f32 lane[4]; } Vector;
typedef struct { f32 m[3][3]; } Rotation;
typedef struct { u8 pad00[0x40]; ps2_u128 position; Rotation rotation; } Actor;
typedef struct {
    s32 pad00;
    s32 object;          /* 0x04 */
    s32 pad08[2];
    Vector normal;       /* 0x10 */
    Vector point;        /* 0x20 */
    u8 pad30[2];
    u8 material;         /* 0x32 */
    u8 pad33[0x2d];
} Hit;
typedef struct {
    s32 actor;                   /* 0x0000 */
    u8 pad0004[0xf4c];
    u8 on_ground;                /* 0x0f50 */
    u8 pad0f51[0xa];
    u8 is_crashing;              /* 0x0f5b */
    u8 pad0f5c[0x2a4];
    ps2_u128 push;               /* 0x1200, in the board's own space */
    Vector points[PROBES];       /* 0x1210 */
    Vector normals[PROBES];      /* 0x1280 */
    f32 distances[PROBES];       /* 0x12f0 */
    s32 pad130c;
    ps2_u128 middle;             /* 0x1310 */
    ps2_u128 forward;            /* 0x1320 */
    ps2_u128 back;               /* 0x1330 */
} Board;

extern s32 av1_gp_0042c570;
extern ps2_u128 av1_gp_0042c560;
extern s32 av1_g_00426fb8;
extern const char av1_g_00426200[]; /* "crash" */
extern void av1_fn_001cdeb8(void *self, s32 a1);
extern s32 av1_fn_001ce0b8(void *self, ps2_u128 from, ps2_u128 way, void *hit, f32 *distance, s32 a5);
extern const char *av1_fn_001fe170(s32 materials, s32 material);
extern s32 av1_fn_00385298(const char *a, const char *b);

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 xz, v;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(v, y, xz);
    return v;
}

static __inline__ Number number(f32 value) {
    Number n;
    PS2_FPU_MFC1_Q(n.q, value);
    return n;
}

static __inline__ f32 value_of(Number n) {
    f32 f;
    PS2_MMI_W0_F(f, n.q);
    return f;
}

static __inline__ f32 vec_x(ps2_u128 v) {
    f32 f;
    PS2_MMI_W0_F(f, v);
    return f;
}

static __inline__ f32 vec_y(ps2_u128 v) {
    f32 f;
    PS2_MMI_PROT3W_W1_NV(f, v);
    return f;
}

static __inline__ f32 vec_z(ps2_u128 v) {
    f32 f;
    PS2_MMI_PEXTUW_Z_W2_NV(f, v);
    return f;
}

static __inline__ void clear(ps2_u128 *v) {
    PS2_MMI_ZERO_NV(*v);
}

static __inline__ ps2_u128 vec_negated(ps2_u128 v) {
    ps2_u128 r;
    PS2_VU0J_V3_VF0(sub, xyzw, r, v);
    return r;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ void add_to(ps2_u128 *a, ps2_u128 b) {
    *a = vec_add(*a, b);
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_square_sum(ps2_u128 v) {
    ps2_u128 one, squares, sum; /* the answer is in lane x */
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    return sum;
}

static __inline__ f32 vec_length_squared(ps2_u128 v) {
    return vec_x(vec_square_sum(v));
}

static __inline__ Number vec_length(ps2_u128 v) {
    f32 length = vec_length_squared(v);
    PS2_FPU_SQRT_S(length, length);
    return number(length);
}

static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 by) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

static __inline__ ps2_u128 vec_normalized(ps2_u128 v) {
    return vec_scaled(v, 1.0f / value_of(vec_length(v)));
}

static __inline__ ps2_u128 side_of(const Rotation *r) {
    return vector(r->m[0][0], r->m[0][1], r->m[0][2]);
}

static __inline__ ps2_u128 forward_of(const Rotation *r) {
    return vector(r->m[1][0], r->m[1][1], r->m[1][2]);
}

static __inline__ ps2_u128 rotated(const Rotation *r, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vector(x * r->m[0][0] + y * r->m[1][0] + z * r->m[2][0],
                  x * r->m[0][1] + y * r->m[1][1] + z * r->m[2][1],
                  x * r->m[0][2] + y * r->m[1][2] + z * r->m[2][2]);
}

/* Looks for the ground at seven places from ahead of the board to behind it, and keeps the middle of the near ones. */
void func_001D0020(Board *self) {
    ps2_u128 forward, way, from, step;
    f32 distance;
    Hit hit;
    s32 is_level, i, found;

    hit.object = 0;
    if (av1_gp_0042c570 == 0) av1_gp_0042c570 = 1;
    clear(&av1_gp_0042c560);
    is_level = !self->on_ground;
    forward = forward_of(&ACTOR(self)->rotation);
    av1_fn_001cdeb8(self, 0);
    way = self->push;
    PS2_VU0J_SETI_K(z, way, 0.0f);
    way = rotated(&ACTOR(self)->rotation, way);
    if (is_level) PS2_VU0J_SETI_K(y, way, 0.0f);
    if (vec_length_squared(way) == 0.0f) {
        way = side_of(&ACTOR(self)->rotation);
    }
    self->forward = forward;
    self->is_crashing = 0;
    way = vec_negated(way);
    way = vec_normalized(way);
    self->back = way;
    step = vec_scaled(way, 0.2f);
    from = vec_sub(ACTOR(self)->position, vec_scaled(step, 3.0f));
    for (i = 0; i < PROBES; i++) {
        if (av1_fn_001ce0b8(self, from, forward, &hit, &distance, 0)) {
            const char *name;

            self->points[i] = hit.point;
            self->distances[i] = distance;
            self->normals[i] = hit.normal;
            name = av1_fn_001fe170(av1_g_00426fb8, hit.material);
            if (name != 0 && av1_fn_00385298(name, av1_g_00426200) == 0) self->is_crashing = 1;
        } else {
            self->distances[i] = NOTHING;
        }
        from = vec_add(from, step);
    }
    clear(&av1_gp_0042c560);
    found = 0;
    for (i = 0; i < PROBES; i++) {
        if (i >= 3) {
            if (self->distances[i] < NOTHING) {
                found++;
                add_to(&av1_gp_0042c560, self->points[i].q);
            }
        }
    }
    if (found > 0) {
        self->middle = av1_gp_0042c560;
        self->middle = vec_scaled(self->middle, 1.0f / (f32)found);
        self->middle = vec_normalized(self->middle);
    }
}
