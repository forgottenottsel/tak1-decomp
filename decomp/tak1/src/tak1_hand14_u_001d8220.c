#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc[]; /* frame time */
extern f32 av1_g_0042b840;   /* pi */

typedef struct {
    f32 m[4][4];
} Matrix;

typedef struct {
    u8 pad00[0x10];
    Matrix placement; /* 0x10 */
} Body;

typedef struct {
    s32 object;
    u8 pad04[0xe0];
    f32 height;   /* 0xe4 */
    u8 pade8[0xc];
    f32 time;     /* 0xf4 */
    u8 padf8[8];
    f32 full;     /* 0x100 */
} Floater;

static __inline__ f32 as_float(s32 bits) {
    f32 f;
    PS2_FPU_MTC1(f, bits);
    return f;
}

/* sin(a), from the VU0 micro program at 0x88. */
static __inline__ f32 vu0_sin(f32 a) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0x88, a);
    return r;
}

static __inline__ void set_translation(Matrix *m, f32 x, f32 y, f32 z) {
    m->m[0][0] = 1.0f; m->m[0][1] = 0.0f; m->m[0][2] = 0.0f; m->m[0][3] = 0.0f;
    m->m[1][0] = 0.0f; m->m[1][1] = 1.0f; m->m[1][2] = 0.0f; m->m[1][3] = 0.0f;
    m->m[2][0] = 0.0f; m->m[2][1] = 0.0f; m->m[2][2] = 1.0f; m->m[2][3] = 0.0f;
    m->m[3][0] = x;    m->m[3][1] = y;    m->m[3][2] = z;    m->m[3][3] = 1.0f;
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

static __inline__ void copy_rows(Matrix *to, const Matrix *from) {
    ps2_u128 *t = (ps2_u128 *)(void *)to;
    const ps2_u128 *f = (const ps2_u128 *)(const void *)from;
    t[0] = f[0];
    t[1] = f[1];
    t[2] = f[2];
    t[3] = f[3];
}

static __inline__ void copy(Matrix *to, const Matrix *from) {
    to->m[0][0] = from->m[0][0]; to->m[0][1] = from->m[0][1]; to->m[0][2] = from->m[0][2]; to->m[0][3] = from->m[0][3];
    to->m[1][0] = from->m[1][0]; to->m[1][1] = from->m[1][1]; to->m[1][2] = from->m[1][2]; to->m[1][3] = from->m[1][3];
    to->m[2][0] = from->m[2][0]; to->m[2][1] = from->m[2][1]; to->m[2][2] = from->m[2][2]; to->m[2][3] = from->m[2][3];
    to->m[3][0] = from->m[3][0]; to->m[3][1] = from->m[3][1]; to->m[3][2] = from->m[3][2]; to->m[3][3] = from->m[3][3];
}

/* Makes the object bob up and down while it is below a quarter of its full height. */
void func_001D8220(Floater *self) {
    Body *body = (Body *)PS2_PTR(*(s32 *)PS2_PTR(self->object + 0xa4));
    Matrix *placement = &body->placement;
    Matrix shift;
    Matrix moved, product;

    if (self->height < self->full * 0.25f) {
        f32 t = self->time;
        self->time = t + av1_g_0043f9bc[0];
        set_translation(&shift, 0.0f, vu0_sin(av1_g_0042b840 * vu0_sin(t * 0.33333334f)) * 0.04f, 0.0f);
        multiply(&product, &shift, placement);
        copy_rows(&moved, &product);
        copy(placement, &moved);
    }
}
