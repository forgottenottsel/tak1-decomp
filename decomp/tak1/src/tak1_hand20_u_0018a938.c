#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b860; /* degrees to radians */
extern s32 av1_g_0042ae8c;
extern const char av1_g_00424708[]; /* "Cactus" */
extern u32 av1_fn_002c1660(void *motion);
extern f32 av1_fn_0018a1c8(s32 animation, s32 frame);
extern s32 av1_fn_002c6370(s32 names, const char *name, s32 missing);

typedef struct { f32 m[9]; } Mat3;
typedef struct { f32 sine, cosine; } SineCosine;
typedef struct { u8 pad00[0xa]; s16 id; } Animation;
typedef struct { u8 pad000[0xf0]; s32 animation; u8 pad0f4[0x14]; u8 motion[4]; } Model;
typedef struct { u8 pad00[0x50]; Mat3 rotation; u8 pad74[0x30]; s32 model; } Object;

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 radians(f32 degrees) { return degrees * av1_g_0042b860; }

static __inline__ f32 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, d, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, a, b);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(sum, one, acc, d);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}

static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}

static __inline__ const Mat3 * set_rotation_x(Mat3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0] = 1.0f; r->m[1] = 0.0f; r->m[2] = 0.0f;
    r->m[3] = 0.0f; r->m[4] = c;    r->m[5] = s;
    r->m[6] = 0.0f; r->m[7] = -s;   r->m[8] = c;
    return r;
}

static __inline__ void copy(Mat3 *to, const Mat3 *from) {
    f32 m0 = from->m[0], m1 = from->m[1], m2 = from->m[2], m3 = from->m[3], m4 = from->m[4], m5 = from->m[5], m6 = from->m[6], m7 = from->m[7], m8 = from->m[8];
    to->m[0] = m0;
    to->m[1] = m1;
    to->m[2] = m2;
    to->m[3] = m3;
    to->m[4] = m4;
    to->m[5] = m5;
    to->m[6] = m6;
    to->m[7] = m7;
    to->m[8] = m8;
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

static __inline__ void rotate_x(Mat3 *a, f32 angle) {
    Mat3 turn;
    multiply(a, set_rotation_x(&turn, angle));
}
/* Tells whether a turned object faces along a direction. */
static __inline__ void test_facing(const Mat3 *rotation, ps2_u128 direction, s32 *facing) {
    *facing = 0;
    if (vec_dot(vec_make(rotation->m[6], rotation->m[7], rotation->m[8]), direction) > 0.0f) *facing = 1;
}

/* How a hit from a direction lands on a cactus, whose animation turns it: 3 when `kind` is the cactus itself,
 * 2 from the side and 0 from above. Tells whether it comes from the front. */
s32 func_0018A938(const Object *self, ps2_u128 direction, s32 kind, u8 *front) {
    s32 result = 0;
    ps2_u128 up;
    Mat3 rotation;
    f32 angle;
    s32 ahead = 0;
    Model *model = (Model *)PS2_PTR(self->model);
    PS2_MMI_PEXTLW_NV(up, 0.0f, 0.0f);
    PS2_MMI_PEXTLW_NV(up, 1.0f, up);
    angle = radians(av1_fn_0018a1c8(((const Animation *)PS2_PTR(model->animation))->id, av1_fn_002c1660(model->motion)));
    copy(&rotation, &self->rotation);
    rotate_x(&rotation, angle);
    test_facing(&rotation, direction, &ahead);
    if (kind == av1_fn_002c6370(av1_g_0042ae8c, av1_g_00424708, -1)) result = 3;
    else if (vec_dot(direction, up) < 0.342f) result = 2;
    *front = ahead;
    return result;
}
