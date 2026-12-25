#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef ps2_u128 Vector;
typedef struct { f32 x, y, z; } Vec3;
typedef struct OPENTAK_MAY_ALIAS { f32 m[4][4]; } Matrix;
typedef struct { f32 m[3][3]; } Rotation;

typedef struct {
    u8 pad00[0x10];
    Matrix transform; /* 0x10 */
} Node;

typedef struct {
    u8 pad_000[0x50];
    Rotation rotation;      /* 0x050 */
    u8 pad_074[0x30];
    s32 node;               /* 0x0a4 */
    u8 pad_0a8[0x1d1];
    u8 scaled;              /* 0x279 */
    u8 pad_27a[7];
    u8 has_offset;          /* 0x281 */
    u8 offset_turns;        /* 0x282: with the actor */
    u8 pad_283[0x6d];
    Vector scale;         /* 0x2f0 */
    u8 pad_300[0x50];
    Vector offset;        /* 0x350 */
} Actor;

static __inline__ f32 lane_x(Vector v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(Vector v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(Vector v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ Vector vector(f32 x, f32 y, f32 z) {
    Vector v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ void add_to(Vector *to, Vector v) { PS2_VU0J_V3K(add, xyzw, *to, *to, v); }
static __inline__ void set_scale(Matrix *r, Vector by, f32 y, f32 z) {
    PS2_MMI_SW_W0(&r->m[0][0], by); r->m[0][1] = 0.0f; r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = y;    r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = z;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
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
static __inline__ Vector rotate(const Rotation *by, Vector v) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vector(x * by->m[0][0] + y * by->m[1][0] + z * by->m[2][0],
                  x * by->m[0][1] + y * by->m[1][1] + z * by->m[2][1],
                  x * by->m[0][2] + y * by->m[1][2] + z * by->m[2][2]);
}
static __inline__ Vector position_of(const Matrix *m) { return vector(m->m[3][0], m->m[3][1], m->m[3][2]); }
static __inline__ void set_position(Matrix *m, Vector v) {
    PS2_MMI_SW_W0(&m->m[3][0], v);
    m->m[3][1] = lane_y(v);
    m->m[3][2] = lane_z(v);
}

static __inline__ Matrix *transform_of(const Actor *self) { return &((Node *)PS2_PTR(self->node))->transform; }

/* Applies the actor's own scale and offset to the matrix of its model. */
void func_0032D1C8(Actor *self) {
    if (self->scaled) {
        Matrix *transform = transform_of(self);
        Matrix scale;

        set_scale(&scale, self->scale, lane_y(self->scale), lane_z(self->scale));
        multiply(transform, &scale, transform);
    }
    if (self->has_offset) {
        Vector position = position_of(transform_of(self));

        if (self->offset_turns) {
            add_to(&position, rotate(&self->rotation, self->offset));
        } else {
            add_to(&position, self->offset);
        }
        set_position(transform_of(self), position);
    }
}
