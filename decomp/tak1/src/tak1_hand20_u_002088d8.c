#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Mat3;
typedef struct { u8 pad0[0x40]; ps2_u128 position; Mat3 rotation; u8 pad74[0x310]; f32 heading; } Actor;
/* Something to hang from: its slope, the way it faces, and whether it can be held from both sides. */
typedef struct { u8 pad0[0x540]; f32 slope; u8 pad544[0x40]; f32 heading; u8 pad588[0x3c]; u32 two_sided : 1; } Ledge;
typedef struct {
    s32 actor; s32 unused; u8 unused_bit : 1; u8 same_way : 1; s32 ledge; u8 pad10[0x50]; ps2_u128 hold;
} Grip;

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))
#define LEDGE(self) ((const Ledge *)PS2_PTR((self)->ledge))

extern void *av1_fn_001a3c98(s32 ledge); /* the place to hang from */
extern u8 av1_gp_0042c5c0[16]; /* where the actor is, seen from its hands */
extern s32 av1_gp_0042c5d0;    /* whether that is set */

typedef struct { f32 sine, cosine; } SineCosine;

/* VU0 micro program at 0xd0: sine in vf2.x and cosine in vf3.x of the angle in vf1.x. */
static __inline__ void sine_cosine(f32 angle, f32 *s, f32 *c) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *s = r.sine;
    *c = r.cosine;
}

static __inline__ void rotation_z(Mat3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0] = c; r->m[1] = s; r->m[2] = 0.0f;
    r->m[3] = -s; r->m[4] = c; r->m[5] = 0.0f;
    r->m[6] = 0.0f; r->m[7] = 0.0f; r->m[8] = 1.0f;
}

static __inline__ const Mat3 *rotation_y(Mat3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0] = c; r->m[1] = 0.0f; r->m[2] = -s;
    r->m[3] = 0.0f; r->m[4] = 1.0f; r->m[5] = 0.0f;
    r->m[6] = s; r->m[7] = 0.0f; r->m[8] = c;
    return r;
}

/* a = a * b */
static __inline__ void multiply(Mat3 *a, const Mat3 *b) {
    Mat3 r;
    r.m[0] = a->m[0] * b->m[0] + a->m[1] * b->m[3] + a->m[2] * b->m[6];
    r.m[1] = a->m[0] * b->m[1] + a->m[1] * b->m[4] + a->m[2] * b->m[7];
    r.m[2] = a->m[0] * b->m[2] + a->m[1] * b->m[5] + a->m[2] * b->m[8];
    r.m[3] = a->m[3] * b->m[0] + a->m[4] * b->m[3] + a->m[5] * b->m[6];
    r.m[4] = a->m[3] * b->m[1] + a->m[4] * b->m[4] + a->m[5] * b->m[7];
    r.m[5] = a->m[3] * b->m[2] + a->m[4] * b->m[5] + a->m[5] * b->m[8];
    r.m[6] = a->m[6] * b->m[0] + a->m[7] * b->m[3] + a->m[8] * b->m[6];
    r.m[7] = a->m[6] * b->m[1] + a->m[7] * b->m[4] + a->m[8] * b->m[7];
    r.m[8] = a->m[6] * b->m[2] + a->m[7] * b->m[5] + a->m[8] * b->m[8];
    a->m[0] = r.m[0]; a->m[1] = r.m[1]; a->m[2] = r.m[2];
    a->m[3] = r.m[3]; a->m[4] = r.m[4]; a->m[5] = r.m[5];
    a->m[6] = r.m[6]; a->m[7] = r.m[7]; a->m[8] = r.m[8];
}

static __inline__ void rotate_y(Mat3 *a, f32 angle) {
    Mat3 turn;
    multiply(a, rotation_y(&turn, angle));
}

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* v * m */
static __inline__ ps2_u128 rotate(ps2_u128 v, const Mat3 *m) {
    f32 x, y, z;
    PS2_MMI_W0_F(x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    return vec3(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4] + z * m->m[7],
                x * m->m[2] + y * m->m[5] + z * m->m[8]);
}
static __inline__ u8 is_same_way(const Grip *self) { return self->same_way; }
static __inline__ ps2_u128 sum(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ const ps2_u128 *body_offset(void) {
    if (av1_gp_0042c5d0 == 0) {
        *(ps2_u128 *)av1_gp_0042c5c0 = vec3(0.0f, -0.75f, 0.0f);
        av1_gp_0042c5d0 = 1;
    }
    return (const ps2_u128 *)av1_gp_0042c5c0;
}

/* Keeps a hanging actor at its ledge: tilts it with the slope, turns it, and puts it below its hands. */
void func_002088D8(Grip *self) {
    f32 slope;

    if (self->ledge == 0) return;
    self->hold = *(const ps2_u128 *)av1_fn_001a3c98(self->ledge);
    slope = LEDGE(self)->slope;
    if (!is_same_way(self)) slope = -slope;
    rotation_z(&ACTOR(self)->rotation, slope);
    rotate_y(&ACTOR(self)->rotation, ACTOR(self)->heading);
    ACTOR(self)->position = sum(self->hold, rotate(*body_offset(), &ACTOR(self)->rotation));
}
