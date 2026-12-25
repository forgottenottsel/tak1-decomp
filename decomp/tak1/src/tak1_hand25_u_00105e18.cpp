#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 row[4]; } Matrix;
typedef struct { u8 pad00[0x30]; ps2_u128 position; } Particle;                        /* 0x40 bytes */
typedef struct { u8 pad00[8]; s32 count; s32 particles; } ParticleList;                /* 0x08, 0x0c */
/* Keeps one particle outside a sphere that moves with a matrix. */
typedef struct {
    s32 pad00;
    s32 list;          /* 0x04 */
    s32 index;         /* 0x08 */
    s32 pad0c;
    ps2_u128 centre;   /* 0x10 */
    s32 matrix;        /* 0x20 */
    f32 radius;        /* 0x24 */
} SphereLimit;

extern "C" {
extern ps2_bool8 av1_fn_002f77f0(s32 list, s32 index);   /* is the particle pinned? */
}

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ bool division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return true;
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 by) { ps2_u128 k; PS2_VU0J_QMTC2(k, by); PS2_VU0J_VBC(mul, x, xyzw, v, v, k); return v; }
/* A number kept in a general register, as this compiler keeps the result of a vector function. */
typedef ps2_u128 Number;
static __inline__ Number number(f32 value) { Number n; PS2_FPU_MFC1_Q(n, value); return n; }
static __inline__ f32 value_of(Number n) { f32 r; PS2_MMI_W0_F(r, n); return r; }

/* Length of a vector. */
static __inline__ Number vec_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    return number(length);
}

/* The point p moved by a matrix. */
static __inline__ ps2_u128 transform_point(const Matrix *m, ps2_u128 p) {
    ps2_u128 moved;
    PS2_VU0J_MATMUL_POINT_H(moved, p, m->row[0], m->row[1], m->row[2], m->row[3]);
    return moved;
}
static __inline__ ParticleList *list_of(const SphereLimit *self) { return (ParticleList *)PS2_PTR(self->list); }
static __inline__ Particle *particle_at(const ParticleList *list, s32 index) { return &((Particle *)PS2_PTR(list->particles))[index]; }
/* Moves a particle, unless something holds it. */
static __inline__ void move_particle(ParticleList *list, s32 index, ps2_u128 position) {
    if (index >= 0 && index < list->count && !av1_fn_002f77f0(PS2_ADDR(list), index)) ((Particle *)PS2_PTR(list->particles))[index].position = position;
}

/* Pushes the particle out to the surface when it is inside the sphere. */
extern "C" void func_00105E18(const SphereLimit *self) {
    const Particle *particle = particle_at(list_of(self), self->index);
    ps2_u128 centre = transform_point((const Matrix *)PS2_PTR(self->matrix), self->centre);
    ps2_u128 way = vec_sub(particle->position, centre);
    f32 length = value_of(vec_length(way));

    if (length < self->radius && !division_overflows(self->radius, length)) {
        move_particle(list_of(self), self->index, vec_add(centre, vec_scaled(way, self->radius / length)));
    }
}
