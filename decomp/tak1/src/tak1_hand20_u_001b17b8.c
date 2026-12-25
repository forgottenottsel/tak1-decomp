#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Mat3;
typedef struct { s16 delta; s16 index; s32 code; } Virtual;
typedef struct { u8 pad00[0x28]; Virtual pad_state; } InputTable;
typedef struct {
    u8 pad00[0x2c];
    f32 stick_x;       /* 0x2c */
    f32 stick_y;       /* 0x30 */
    u8 pad34[4];
    f32 forward;       /* 0x38 */
    u8 pad3c[0x30];
    u8 is_connected;   /* 0x6c */
} Pad;
typedef struct {
    u8 pad00[0x10];
    ps2_u128 position;  /* 0x10 */
    ps2_u128 direction; /* 0x20 */
} Camera;

extern s32 av1_g_0042a8fc;   /* the input object, which starts with its vtable */
extern f32 av1_g_0043f9bc[]; /* turning speed */
extern void av1_fn_002269d0(void *eye, void *target, void *up, s32 camera);

static __inline__ const Pad *pad_state(s32 *input, s32 player) {
    const Virtual *v = &((const InputTable *)PS2_PTR(*input))->pad_state;
    return (const Pad *)PS2_PTR(PS2_CALLFN(s32, (void *, s32), v->code)((u8 *)input + v->delta, player));
}
static __inline__ f32 stick_x(const Pad *pad) { return pad->is_connected ? pad->stick_x : 0.0f; }
static __inline__ f32 stick_y(const Pad *pad) { return pad->is_connected ? pad->stick_y : 0.0f; }
static __inline__ f32 forward(const Pad *pad) { return pad->is_connected ? pad->forward : 0.0f; }

typedef struct { f32 sine, cosine; } SineCosine;

/* VU0 micro program at 0xd0: sine in vf2.x and cosine in vf3.x of the angle in vf1.x. */
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}

static __inline__ const Mat3 *rotation_x(Mat3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0] = 1.0f; r->m[1] = 0.0f; r->m[2] = 0.0f;
    r->m[3] = 0.0f; r->m[4] = c; r->m[5] = s;
    r->m[6] = 0.0f; r->m[7] = -s; r->m[8] = c;
    return r;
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

static __inline__ void rotate_x(Mat3 *a, f32 angle) {
    Mat3 turn;
    multiply(a, rotation_x(&turn, angle));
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

static __inline__ ps2_u128 scaled(ps2_u128 v, f32 by) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, by);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

static __inline__ void set_vec3(ps2_u128 *v, f32 x, f32 y, f32 z) { *v = vec3(x, y, z); }

/* Flies the free camera with the sticks of the first player: turns its direction and moves along it. */
void func_001B17B8(Camera *self, s32 camera) {
    f32 speed = av1_g_0043f9bc[0];
    const Pad *pad = pad_state((s32 *)PS2_PTR(av1_g_0042a8fc), 0);
    f32 yaw = stick_x(pad);
    f32 pitch = stick_y(pad);
    f32 ahead = forward(pad);
    Mat3 turn;
    ps2_u128 up;
    ps2_u128 target;

    rotation_y(&turn, -yaw * speed);
    rotate_x(&turn, pitch * speed);
    set_vec3(&up, 0.0f, 1.0f, 0.0f);
    self->direction = rotate(self->direction, &turn);
    self->position = add(self->position, scaled(self->direction, 4.0f * ahead * speed));
    target = add(self->position, self->direction);
    av1_fn_002269d0(&self->position, &target, &up, camera);
}
