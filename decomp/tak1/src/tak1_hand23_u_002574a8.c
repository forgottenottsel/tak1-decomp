#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* The game's OpenGL-like matrix stacks, three matrices each; stack 0 holds the projection. */
typedef union OPENTAK_MAY_ALIAS { ps2_u128 row[4]; f32 f[16]; } Matrix;

extern s32 av1_gp_00428ae8[2]; /* depth of each stack */
extern u8 av1_gp_00428af8[2];  /* per stack: the matrix is known to be affine */
extern u8 av1_gp_00428afb;     /* the matrix sent to the renderer has changed */
extern u8 av1_g_00436f30[];
extern const f32 av1_g_0042b860; /* radians in a degree */
extern s32 av1_fn_00257d70(s32 mode);
extern void av1_fn_00377398(s32 matrix);

static __inline__ void set_identity(Matrix *m) {
    ps2_u128 x, y, z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2_VF0(0x30, m);
    PS2_VU0J_SQC2(x, 0, m);
}

typedef struct { f32 sine, cosine; } SineCosine;

static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}

/* Loads a perspective projection, as gluPerspective does, with the y axis pointing down. */
void func_002574A8(f32 fovy, f32 aspect, f32 near_z, f32 far_z) {
    f32 half = fovy * av1_g_0042b860 * 0.5f;
    f32 range = near_z - far_z;
    f32 scale = (near_z + far_z) / range;
    f32 depth = 2.0f * near_z * far_z / range;
    Matrix *m = (Matrix *)(av1_g_00436f30 + av1_gp_00428ae8[0] * 0x40);
    f32 sine, cosine, cot;
    sine_cosine(half, &sine, &cosine);
    set_identity(m);
    cot = cosine / sine;
    m->f[0] = cot / aspect;
    m->f[5] = -cot;
    m->f[10] = scale;
    m->f[11] = -1.0f;
    m->f[14] = depth;
    m->f[15] = 0.0f;
    av1_gp_00428af8[0] = 0;
    av1_fn_00377398(av1_fn_00257d70(0));
    av1_gp_00428afb = 1;
}
