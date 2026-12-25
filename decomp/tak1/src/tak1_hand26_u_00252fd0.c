#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x18];
    f32 x;     /* 0x18 */
    f32 y;     /* 0x1c */
    f32 angle; /* 0x20 */
} Placement;

typedef struct {
    ps2_u128 columns[4];
} Matrix;

typedef struct {
    f32 sine;
    f32 cosine;
} SineCosine;

extern s32 av1_gp_0042cbe0; /* the matrix has been set up */
extern u8 av1_g_00436830[];

#define MATRIX ((Matrix *)(void *)av1_g_00436830)

static __inline__ void matrix_identity(Matrix *m) {
    ps2_u128 z, y, x;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2_VF0(0x30, m);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2(x, 0x00, m);
}

static __inline__ void matrix_rotate_z(Matrix *m, f32 angle) {
    SineCosine r;
    f32 *f = (f32 *)(void *)m;
    f32 s, c;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    s = r.sine;
    c = r.cosine;
    f[0] = c; f[1] = s; f[2] = 0.0f; f[3] = 0.0f;
    f[4] = -s; f[5] = c; f[6] = 0.0f; f[7] = 0.0f;
    f[8] = 0.0f; f[9] = 0.0f; f[10] = 1.0f; f[11] = 0.0f;
    f[12] = 0.0f; f[13] = 0.0f; f[14] = 0.0f; f[15] = 1.0f;
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* The column is written as a quad and its second and third values again on their own. */
static __inline__ void set_column(Matrix *m, ps2_u128 v) {
    f32 *f = (f32 *)(void *)m;
    PS2_MMI_SW_W0(&f[8], v);
    f[9] = vec_y(v);
    f[10] = vec_z(v);
}

/* The matrix of a placement: turned by its angle, then moved to its position. */
Matrix *func_00252FD0(const Placement *placement) {
    if (!av1_gp_0042cbe0) av1_gp_0042cbe0 = 1;
    if (placement->angle == 0.0f) matrix_identity(MATRIX);
    else matrix_rotate_z(MATRIX, placement->angle);
    set_column(MATRIX, vec_make(placement->x, placement->y, 1.0f));
    return MATRIX;
}
