#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Its floats are also written one at a time. */
typedef struct OPENTAK_MAY_ALIAS { ps2_u128 row[4]; } Mtx;

static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 times(ps2_u128 v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, k, v, k);
    return k;
}
static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

static __inline__ void set_pos(f32 *m, ps2_u128 p) {
    PS2_MMI_SW_W0(m + 12, p);
    m[13] = vec_y(p);
    m[14] = vec_z(p);
}

static __inline__ void mtx_scale(f32 *m, f32 s) {
    m[0] = s; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
    m[4] = 0.0f; m[5] = s; m[6] = 0.0f; m[7] = 0.0f;
    m[8] = 0.0f; m[9] = 0.0f; m[10] = s; m[11] = 0.0f;
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
}

/* out = local * parent */
static __inline__ void mtx_mul(Mtx *out, const Mtx *local, const Mtx *parent) {
    ps2_u128 l0 = local->row[0], l1 = local->row[1], l2 = local->row[2], l3 = local->row[3];
    ps2_u128 p0 = parent->row[0], p1 = parent->row[1], p2 = parent->row[2], p3 = parent->row[3];
    PS2_VU0J_MATMUL_ROW_IP_V(l0, p0, p1, p2, p3);
    PS2_VU0J_MATMUL_ROW_IP_V(l1, p0, p1, p2, p3);
    PS2_VU0J_MATMUL_ROW_IP_V(l2, p0, p1, p2, p3);
    PS2_VU0J_MATMUL_ROW_IP_V(l3, p0, p1, p2, p3);
    out->row[0] = l0;
    out->row[1] = l1;
    out->row[2] = l2;
    out->row[3] = l3;
}

typedef struct { u8 pad00[0x14]; u8 changed; } Owner;
typedef struct { u8 pad00[0x30]; f32 x, y, z; } Shape;
typedef struct {
    Mtx frame;
    u8 pad40[0x90];
    s32 owner;      /* 0xd0 */
    u8 padd4[4];
    s32 shape;      /* 0xd8 */
    u8 size;        /* 0xdc: in 32nds */
} Part;

/* Scales a part around its middle by its size, and marks its owner as changed. */
void func_002BFA30(Part *self) {
    union { f32 f[16]; Mtx m; } scale;
    f32 size = (f32)self->size * (1.0f / 32.0f);
    const Shape *shape;
    ps2_u128 middle;

    mtx_scale(scale.f, size);
    shape = (const Shape *)PS2_PTR(self->shape);
    middle = vec(shape->x, shape->y, shape->z);
    set_pos(scale.f, minus(middle, times(middle, size)));
    mtx_mul(&self->frame, &scale.m, &self->frame);
    ((Owner *)PS2_PTR(self->owner))->changed = 1;
}
