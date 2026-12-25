#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_002269d0(void *position, const void *target, const void *up, void *out);
extern void av1_fn_002293f8(void *self, void *target);
extern s32 av1_gp_0042a8fc;
extern f32 av1_g_0043f9bc[];
extern const u8 av1_g_700023d0[];
}

typedef struct { f32 m[3][3]; } Matrix3;
typedef struct {
    u8 pad00[0x30];
    f32 yaw;          /* 0x30 */
    f32 pitch;
    f32 pitch_min;
    f32 pitch_max;
    u8 pad40[4];
    s32 pad;          /* 0x44: the controller that turns the camera, or -1 */
    u8 pad48[8];
    ps2_u128 offset;  /* 0x50 */
    ps2_u128 position;
    ps2_u128 target;  /* 0x70 */
} OrbitCamera;
typedef struct { u8 pad00[0x34]; f32 right_x; f32 right_y; u8 pad3c[0x30]; u8 connected; } PadState;
typedef struct { u8 pad00[0x28]; s16 delta; s16 pad2a; s32 get_state; } InputVtbl;
typedef struct { s32 vtable; } Input;

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle);
}
static __inline__ void set_rotation_x(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = c;    r->m[1][2] = s;
    r->m[2][0] = 0.0f; r->m[2][1] = -s;   r->m[2][2] = c;
}
static __inline__ const Matrix3 *set_rotation_y(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = 0.0f; r->m[0][2] = -s;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f;
    r->m[2][0] = s;    r->m[2][1] = 0.0f; r->m[2][2] = c;
    return r;
}
/* m = m * by */
static __inline__ void multiply_by(Matrix3 *m, const Matrix3 *by) {
    Matrix3 product;
    product.m[0][0] = m->m[0][0] * by->m[0][0] + m->m[0][1] * by->m[1][0] + m->m[0][2] * by->m[2][0];
    product.m[0][1] = m->m[0][0] * by->m[0][1] + m->m[0][1] * by->m[1][1] + m->m[0][2] * by->m[2][1];
    product.m[0][2] = m->m[0][0] * by->m[0][2] + m->m[0][1] * by->m[1][2] + m->m[0][2] * by->m[2][2];
    product.m[1][0] = m->m[1][0] * by->m[0][0] + m->m[1][1] * by->m[1][0] + m->m[1][2] * by->m[2][0];
    product.m[1][1] = m->m[1][0] * by->m[0][1] + m->m[1][1] * by->m[1][1] + m->m[1][2] * by->m[2][1];
    product.m[1][2] = m->m[1][0] * by->m[0][2] + m->m[1][1] * by->m[1][2] + m->m[1][2] * by->m[2][2];
    product.m[2][0] = m->m[2][0] * by->m[0][0] + m->m[2][1] * by->m[1][0] + m->m[2][2] * by->m[2][0];
    product.m[2][1] = m->m[2][0] * by->m[0][1] + m->m[2][1] * by->m[1][1] + m->m[2][2] * by->m[2][1];
    product.m[2][2] = m->m[2][0] * by->m[0][2] + m->m[2][1] * by->m[1][2] + m->m[2][2] * by->m[2][2];
    m->m[0][0] = product.m[0][0]; m->m[0][1] = product.m[0][1]; m->m[0][2] = product.m[0][2];
    m->m[1][0] = product.m[1][0]; m->m[1][1] = product.m[1][1]; m->m[1][2] = product.m[1][2];
    m->m[2][0] = product.m[2][0]; m->m[2][1] = product.m[2][1]; m->m[2][2] = product.m[2][2];
}
static __inline__ void rotate_y(Matrix3 *m, f32 angle) { Matrix3 step; multiply_by(m, set_rotation_y(&step, angle)); }
static __inline__ ps2_u128 turned(ps2_u128 v, const Matrix3 *m) {
    return vec_make(lane_x(v) * m->m[0][0] + lane_y(v) * m->m[1][0] + lane_z(v) * m->m[2][0],
                    lane_x(v) * m->m[0][1] + lane_y(v) * m->m[1][1] + lane_z(v) * m->m[2][1],
                    lane_x(v) * m->m[0][2] + lane_y(v) * m->m[1][2] + lane_z(v) * m->m[2][2]);
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 by) { ps2_u128 q; ps2_u128 r; PS2_VU0J_QMTC2(q, by); PS2_VU0J_VBC(mul, x, xyzw, r, v, q); return r; }
static __inline__ const PadState *input_pad(s32 input, s32 pad) {
    const InputVtbl *vtable = (const InputVtbl *)PS2_PTR(*(const s32 *)PS2_PTR(input));
    return PS2_CALLFN(const PadState *, (s32, s32), vtable->get_state)(input + vtable->delta, pad);
}
static __inline__ f32 pad_right_x(const PadState *pad) { return pad->connected ? pad->right_x : 0.0f; }
static __inline__ f32 pad_right_y(const PadState *pad) { return pad->connected ? pad->right_y : 0.0f; }

/* Turns the camera with the right stick and places it five units from its target. */
extern "C" void func_00229048(OrbitCamera *self, void *view) {
    if (self->pad != -1) {
        const PadState *pad = input_pad(av1_gp_0042a8fc, self->pad);
        f32 turn = pad_right_x(pad);
        f32 tilt = pad_right_y(pad);
        f32 rate = av1_g_0043f9bc[0];
        self->pitch += tilt * rate;
        if (self->pitch < self->pitch_min) {
            self->pitch = self->pitch_min;
        }
        if (self->pitch > self->pitch_max) {
            self->pitch = self->pitch_max;
        }
        self->yaw += turn * rate;
    }
    Matrix3 facing;
    ps2_u128 target;
    av1_fn_002293f8(self, &target);
    set_rotation_x(&facing, -self->pitch);
    rotate_y(&facing, self->yaw);
    ps2_u128 position = vec_add(target, scaled(turned(self->offset, &facing), 5.0f));
    av1_fn_002269d0(&position, &target, av1_g_700023d0, view);
    self->position = position;
    self->target = target;
}
