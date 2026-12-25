#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 m[3][3];
} Matrix3;

typedef struct {
    u8 pad_00[0x40];
    f32 world[4][4];     /* 0x40 */
} Frame;

typedef struct {
    u8 pad_00[0xc0];
    s32 parent;          /* 0xc0: Node */
    u8 pad_c4[0x14];
    s32 frame;           /* 0xd8: Frame */
} Node;

#define NODE(p) ((const Node *)PS2_PTR(p))
#define FRAME(p) ((const Frame *)PS2_PTR(p))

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

static __inline__ void rotation_of(Matrix3 *out, const f32 (*m)[4]) {
    out->m[0][0] = m[0][0];
    out->m[0][1] = m[0][1];
    out->m[0][2] = m[0][2];
    out->m[1][0] = m[1][0];
    out->m[1][1] = m[1][1];
    out->m[1][2] = m[1][2];
    out->m[2][0] = m[2][0];
    out->m[2][1] = m[2][1];
    out->m[2][2] = m[2][2];
}

static __inline__ void transpose(Matrix3 *m) {
    Matrix3 t;
    set(&t, m->m[0][0], m->m[1][0], m->m[2][0], m->m[0][1], m->m[1][1], m->m[2][1], m->m[0][2], m->m[1][2], m->m[2][2]);
    copy(m, &t);
}

#define CELL(r, c) (a->m[r][0] * b->m[0][c] + a->m[r][1] * b->m[1][c] + a->m[r][2] * b->m[2][c])

static __inline__ Matrix3 multiply(const Matrix3 *a, const Matrix3 *b) {
    Matrix3 r;
    set(&r, CELL(0, 0), CELL(0, 1), CELL(0, 2), CELL(1, 0), CELL(1, 1), CELL(1, 2), CELL(2, 0), CELL(2, 1), CELL(2, 2));
    return r;
}

/* A node's rotation relative to its parent; the identity if it has none. */
void func_002BEF10(const Node *node, Matrix3 *out) {
    if (node->parent != 0) {
        Matrix3 own, parent;
        rotation_of(&own, FRAME(node->frame)->world);
        rotation_of(&parent, FRAME(NODE(node->parent)->frame)->world);
        transpose(&parent);
        {
            Matrix3 local = multiply(&parent, &own);
            copy(out, &local);
        }
    } else {
        set(out, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    }
}
