#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern const void *av1_fn_002c03d0(s32 bone);
extern void av1_fn_002e0030(void *self, s32 a1);
extern void av1_fn_002e9c68(void *self, s32 a1, s32 a2);
extern s32 av1_gp_0042ac64;
extern s32 av1_gp_0042ac68;
}

typedef struct {
    ps2_u128 row[4];
} Matrix4;

typedef struct {
    s32 unk0;
    s32 kind;
    s32 bone;
    s32 unkc;
    ps2_u128 rest;
    ps2_u128 start;
    ps2_u128 velocity;
    ps2_u128 previous;
    ps2_u128 current;
    u8 unk60[0x10];
    f32 mass;
    f32 inverse_mass;
    u8 unk78[0x18];
} Particle;

typedef struct {
    u8 unk0[8];
    s32 count;
    s32 matrices;
    s32 world;
    u8 unk14[0x40];
    s32 particles;
    u8 unk58[0xd8];
    u8 is_asleep;
} Cloth;

#define PARTICLE(self, i) (&((Particle *)PS2_PTR((self)->particles))[i])

/* Pinned particles follow the body; the others move freely. */
static __inline__ bool has_kind(const Particle *particle, s32 kind) { return (particle->kind & kind) != 0; }
static __inline__ bool is_pinned(const Particle *particle) { return !has_kind(particle, av1_gp_0042ac68) && has_kind(particle, av1_gp_0042ac64); }

static __inline__ ps2_u128 transform_point(const Matrix4 *m, ps2_u128 point) {
    ps2_u128 out;
    PS2_VU0J_MATMUL_POINT(out, point, m->row[0], m->row[1], m->row[2], m->row[3]);
    return out;
}

static __inline__ ps2_u128 vec_zero(void) {
    ps2_u128 zero;
    PS2_MMI_ZERO_NV(zero);
    return zero;
}

#define MATRICES(self) ((Matrix4 *)PS2_PTR((self)->matrices))
static __inline__ void matrix_set_position(Matrix4 *m, ps2_u128 position) { m->row[3] = position; }

/* Moves the matrix of a pinned particle to where its bone carries it. */
static __inline__ void follow_bone(Matrix4 *matrix, const Cloth *self, s32 i) {
    ps2_u128 on_body = transform_point((const Matrix4 *)av1_fn_002c03d0(PARTICLE(self, i)->bone), PARTICLE(self, i)->rest);

    matrix_set_position(matrix, transform_point((const Matrix4 *)PS2_PTR(self->world), on_body));
}

/* Puts every particle at its starting place and at rest: pinned ones on the body, the others at the given points. */
extern "C" void func_002EDBE8(Cloth *self, const ps2_u128 *points, s32 a2) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (is_pinned(PARTICLE(self, i))) {
            PARTICLE(self, i)->inverse_mass = 0.0f;
            if (PARTICLE(self, i)->bone) {
                follow_bone(&MATRICES(self)[i], self, i);
            } else {
                matrix_set_position(&MATRICES(self)[i], PARTICLE(self, i)->rest);
            }
        } else {
            PARTICLE(self, i)->inverse_mass = PARTICLE(self, i)->mass;
            matrix_set_position(&MATRICES(self)[i], points[i]);
        }
    }
    self->is_asleep = 0;
    av1_fn_002e9c68(self, 0, a2);
    for (i = 0; i < self->count; i++) {
        PARTICLE(self, i)->start = MATRICES(self)[i].row[3];
        PARTICLE(self, i)->current = PARTICLE(self, i)->start;
        PARTICLE(self, i)->previous = PARTICLE(self, i)->current;
        PARTICLE(self, i)->velocity = vec_zero();
    }
    av1_fn_002e0030(self, 0);
}
