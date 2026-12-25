#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002bef10(const void *node, void *rotation);
extern void av1_fn_00332ea8(s32 world, void *local);

typedef struct {
    f32 m[3][3];
} Matrix3;

typedef struct {
    ps2_u128 row[4];
} Matrix4;

typedef struct {
    u8 pad_00[0x80];
    Matrix4 local;       /* 0x80 */
    u8 pad_c0[0x18];
    s32 frame;           /* 0xd8 */
} Node;

static __inline__ void set(Matrix3 *out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i) {
    out->m[0][0] = a;
    out->m[0][1] = b;
    out->m[0][2] = c;
    out->m[1][0] = d;
    out->m[1][1] = e;
    out->m[1][2] = f;
    out->m[2][0] = g;
    out->m[2][1] = h;
    out->m[2][2] = i;
}

static __inline__ void copy(Matrix3 *out, const Matrix3 *in) {
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = in->m[0][1];
    out->m[0][2] = in->m[0][2];
    out->m[1][0] = in->m[1][0];
    out->m[1][1] = in->m[1][1];
    out->m[1][2] = in->m[1][2];
    out->m[2][0] = in->m[2][0];
    out->m[2][1] = in->m[2][1];
    out->m[2][2] = in->m[2][2];
}

#define CELL(r, c) (a->m[r][0] * b->m[0][c] + a->m[r][1] * b->m[1][c] + a->m[r][2] * b->m[2][c])

static __inline__ Matrix3 multiply(const Matrix3 *a, const Matrix3 *b) {
    Matrix3 r;
    set(&r, CELL(0, 0), CELL(0, 1), CELL(0, 2), CELL(1, 0), CELL(1, 1), CELL(1, 2), CELL(2, 0), CELL(2, 1), CELL(2, 2));
    return r;
}

static __inline__ void from_rotation(Matrix4 *out, const Matrix3 *in) {
    f32 (*m)[4] = (f32 (*)[4])(void *)out;
    m[0][0] = in->m[0][0];
    m[0][1] = in->m[0][1];
    m[0][2] = in->m[0][2];
    m[0][3] = 0.0f;
    m[1][0] = in->m[1][0];
    m[1][1] = in->m[1][1];
    m[1][2] = in->m[1][2];
    m[1][3] = 0.0f;
    m[2][0] = in->m[2][0];
    m[2][1] = in->m[2][1];
    m[2][2] = in->m[2][2];
    m[2][3] = 0.0f;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

/* m = by * m */
static __inline__ void premultiply(Matrix4 *m, const Matrix4 *by) {
    ps2_u128 a = by->row[0], b = by->row[1], c = by->row[2], d = by->row[3];
    ps2_u128 r0 = m->row[0], r1 = m->row[1], r2 = m->row[2], r3 = m->row[3];
    PS2_VU0J_MATMUL_ROW_IP_V(a, r0, r1, r2, r3);
    PS2_VU0J_MATMUL_ROW_IP_V(b, r0, r1, r2, r3);
    PS2_VU0J_MATMUL_ROW_IP_V(c, r0, r1, r2, r3);
    PS2_VU0J_MATMUL_ROW_IP_V(d, r0, r1, r2, r3);
    m->row[0] = a;
    m->row[1] = b;
    m->row[2] = c;
    m->row[3] = d;
}

/* Turns a node by a rotation given in its parent's space. */
void func_002BF1D8(Node *node, const Matrix3 *turn) {
    Matrix3 relative, rotation;
    Matrix4 m;
    av1_fn_00332ea8(node->frame + 0x40, &node->local);
    av1_fn_002bef10(node, &relative);
    {
        Matrix3 t = multiply(turn, &relative);
        copy(&rotation, &t);
    }
    from_rotation(&m, &rotation);
    premultiply(&node->local, &m);
}
