#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Mat3;

/* One of the two swinging ropes; every pair holds the upper and the lower half. */
typedef struct {
    ps2_u128 points[4];
    f32 rest_pitch[2], rest_roll[2];
    f32 pitch[2], pitch_speed[2];
    f32 roll[2], roll_speed[2];
    f32 pitch_target[2], roll_target[2];
    u8 pad80[0x20];
} Rope;
typedef struct { u8 pad000[0x4f0]; Rope ropes[2]; f32 tilt; f32 tilt_speed; } Bridge;

/* VU0 micro program at 0xd0: sine in vf2.x and cosine in vf3.x of the angle in vf1.x. */
static __inline__ void sine_cosine(f32 angle, f32 *s, f32 *c) {
    f32 sine, cosine;
    PS2_VU0J_MICRO2(sine, cosine, 0xd0, angle);
    *s = sine;
    *c = cosine;
}

static __inline__ void rotation_x(Mat3 *r, f32 angle) {
    f32 sc[2], s, c;
    sine_cosine(angle, &sc[0], &sc[1]);
    s = sc[0];
    c = sc[1];
    r->m[0] = 1.0f; r->m[1] = 0.0f; r->m[2] = 0.0f;
    r->m[3] = 0.0f; r->m[4] = c; r->m[5] = s;
    r->m[6] = 0.0f; r->m[7] = -s; r->m[8] = c;
}

static __inline__ const Mat3 *rotation_y(Mat3 *r, f32 angle) {
    f32 sc[2], s, c;
    sine_cosine(angle, &sc[0], &sc[1]);
    s = sc[0];
    c = sc[1];
    r->m[0] = c; r->m[1] = 0.0f; r->m[2] = -s;
    r->m[3] = 0.0f; r->m[4] = 1.0f; r->m[5] = 0.0f;
    r->m[6] = s; r->m[7] = 0.0f; r->m[8] = c;
    return r;
}

/* a = a * b; the first element leaves out a[1] * b[3], which is 0 for a turn about y */
static __inline__ void multiply(Mat3 *a, const Mat3 *b) {
    Mat3 r;
    r.m[0] = a->m[0] * b->m[0] + a->m[2] * b->m[6];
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
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }

/* Places the inner end of one rope half: its length, turned by the half's pitch and the bridge's tilt, from the outer end. */
void func_00197C28(Bridge *self, Rope *rope, s32 half) {
    Mat3 turn;
    rotation_x(&turn, rope->pitch[half]);
    if (half == 0) {
        if (self->tilt != 0.0f) rotate_y(&turn, self->tilt);
        rope->points[1] = add(rope->points[0], rotate(vec3(0.0f, 0.0f, rope->roll[half]), &turn));
    } else {
        if (self->tilt != 0.0f) rotate_y(&turn, -self->tilt);
        rope->points[2] = add(rope->points[3], rotate(vec3(0.0f, 0.0f, -rope->roll[half]), &turn));
    }
}
