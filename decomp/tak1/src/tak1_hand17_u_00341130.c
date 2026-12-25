#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_gp_0042b860; /* degrees to radians */

typedef struct {
    f32 m[4][4];
} Matrix;

typedef struct { f32 sine, cosine; } SineCosine;

typedef struct {
    u8 pad_00[0x1c];
    s32 pixel_width;     /* 0x1c */
    s32 pixel_height;    /* 0x20 */
    f32 x, y;            /* 0x24 */
    f32 width, height;   /* 0x2c: 0 for the size in pixels */
    f32 scale_x, scale_y; /* 0x34 */
    f32 centre_x, centre_y; /* 0x3c: part of the size */
    f32 offset_x, offset_y; /* 0x44 */
    f32 angle;           /* 0x4c: degrees */
} Sprite;

/* The bits of a number. */
typedef union {
    f32 value;
    s32 bits;
} FloatBits;

/* Whether all bits of a number are 0. */
static __inline__ s32 is_zero(f32 f) {
    FloatBits u;
    u.value = f;
    return u.bits == 0;
}

static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}

/* a * b */
static __inline__ void multiply(Matrix *r, const Matrix *a, const Matrix *b) {
    const ps2_u128 *p = (const ps2_u128 *)(const void *)a;
    const ps2_u128 *q = (const ps2_u128 *)(const void *)b;
    ps2_u128 *out = (ps2_u128 *)(void *)r;
    ps2_u128 a0 = p[0], a1 = p[1], a2 = p[2], a3 = p[3];
    ps2_u128 b0 = q[0], b1 = q[1], b2 = q[2], b3 = q[3];
    PS2_VU0J_MATMUL_ROW_IP_V(a0, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a1, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a2, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a3, b0, b1, b2, b3);
    out[0] = a0;
    out[1] = a1;
    out[2] = a2;
    out[3] = a3;
}

static __inline__ void set_rotation_z(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = s;    r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = -s;   r->m[1][1] = c;    r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f; r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}

static __inline__ void set_translation(Matrix *r, f32 x, f32 y, f32 z) {
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f; r->m[2][3] = 0.0f;
    r->m[3][0] = x;    r->m[3][1] = y;    r->m[3][2] = z;    r->m[3][3] = 1.0f;
}

/* Matrix that puts a sprite on the screen: its centre, scale, turn and place. */
void func_00341130(const Sprite *self, Matrix *out) {
    Matrix m;
    f32 width = self->width;
    f32 height = self->height;
    if (is_zero(width)) {
        width = (f32)self->pixel_width;
    }
    if (is_zero(height)) {
        height = (f32)self->pixel_height;
    }
    out->m[0][0] = self->scale_x; out->m[0][1] = 0.0f; out->m[0][2] = 0.0f; out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f; out->m[1][1] = self->scale_y; out->m[1][2] = 0.0f; out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f; out->m[2][1] = 0.0f; out->m[2][2] = 1.0f; out->m[2][3] = 0.0f;
    out->m[3][0] = width * -self->centre_x * self->scale_x;
    out->m[3][1] = height * -self->centre_y * self->scale_y;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
    if (is_zero(self->angle)) {
        out->m[3][0] += self->x + self->offset_x;
        out->m[3][1] += self->y + self->offset_y;
    } else {
        set_rotation_z(&m, self->angle * av1_gp_0042b860);
        multiply(out, out, &m);
        set_translation(&m, self->x + self->offset_x, self->y + self->offset_y, 0.0f);
        multiply(out, out, &m);
    }
}
