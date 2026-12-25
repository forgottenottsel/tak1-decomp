#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 m[4][4];
} Matrix;

typedef struct {
    ps2_u128 row[4];
} MatrixRows;

typedef struct {
    u8 pad_00[0x10];
    MatrixRows matrix;  /* 0x10 */
} Node;

typedef struct {
    u8 pad_000[0xa4];
    s32 node;           /* 0x0a4: Node */
    u8 pad_0a8[0x398];
    ps2_u128 scale;     /* 0x440: x, y, z */
} Actor;

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_bool8 is_scaled(ps2_u128 v) { return lane_x(v) != 1.0f || lane_y(v) != 1.0f || lane_z(v) != 1.0f; }

static __inline__ void matrix_scale(Matrix *s, ps2_u128 v) {
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    PS2_MMI_SW_W0(&s->m[0][0], v); s->m[0][1] = 0.0f; s->m[0][2] = 0.0f; s->m[0][3] = 0.0f;
    s->m[1][0] = 0.0f; s->m[1][1] = y; s->m[1][2] = 0.0f; s->m[1][3] = 0.0f;
    s->m[2][0] = 0.0f; s->m[2][1] = 0.0f; s->m[2][2] = z; s->m[2][3] = 0.0f;
    s->m[3][0] = 0.0f; s->m[3][1] = 0.0f; s->m[3][2] = 0.0f; s->m[3][3] = 1.0f;
}

/* m = m * s */
static __inline__ void matrix_times(MatrixRows *m, const MatrixRows *s) {
    ps2_u128 r0 = m->row[0], r1 = m->row[1], r2 = m->row[2], r3 = m->row[3];
    ps2_u128 s0 = s->row[0], s1 = s->row[1], s2 = s->row[2], s3 = s->row[3];
    PS2_VU0J_MATMUL_ROW_IP_V(r0, s0, s1, s2, s3);
    PS2_VU0J_MATMUL_ROW_IP_V(r1, s0, s1, s2, s3);
    PS2_VU0J_MATMUL_ROW_IP_V(r2, s0, s1, s2, s3);
    PS2_VU0J_MATMUL_ROW_IP_V(r3, s0, s1, s2, s3);
    m->row[0] = r0;
    m->row[1] = r1;
    m->row[2] = r2;
    m->row[3] = r3;
}

/* Applies the actor's scale to the matrix of its node, unless it is 1 on every axis. */
void func_00194F88(Actor *self) {
    if (is_scaled(self->scale)) {
        Matrix s;
        matrix_scale(&s, self->scale);
        matrix_times(&((Node *)PS2_PTR(self->node))->matrix, (const MatrixRows *)(const void *)&s);
    }
}
