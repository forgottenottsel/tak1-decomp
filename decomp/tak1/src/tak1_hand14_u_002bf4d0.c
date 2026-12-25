#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Its floats are also written one at a time. */
typedef struct OPENTAK_MAY_ALIAS { ps2_u128 row[4]; } Mtx;

/* Where and how a model is drawn. */
typedef struct {
    ps2_u128 pos;
    ps2_u128 scale;
    ps2_u128 turn; /* quaternion */
} Placement;

static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* v / |v| */
static __inline__ ps2_u128 quat_normalize(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 sq;
    PS2_VU0J_ONE(one);
    PS2_VU0J_SQR(sq, v);
    PS2_VU0J_DOT4_TAIL(sq, one);
    PS2_VU0J_MUL_RSQRT(sq, v, sq);
    return sq;
}

/* Rotation matrix of a unit quaternion, from the VU0 microprogram at 8. */
static __inline__ void mtx_from_quat(Mtx *m, ps2_u128 q) {
    PS2_VU0J_MICRO_ROWS(m->row[0], m->row[1], m->row[2], m->row[3], 0x8, q);
}

static __inline__ void mtx_scale(f32 *m, ps2_u128 s) {
    f32 y = vec_y(s);
    f32 z = vec_z(s);
    PS2_MMI_SW_W0(m, s); m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
    m[4] = 0.0f; m[5] = y; m[6] = 0.0f; m[7] = 0.0f;
    m[8] = 0.0f; m[9] = 0.0f; m[10] = z; m[11] = 0.0f;
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
}

static __inline__ void set_pos(f32 *m, ps2_u128 p) {
    PS2_MMI_SW_W0(m + 12, p);
    m[13] = vec_y(p);
    m[14] = vec_z(p);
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

typedef struct { u8 pad00[0x40]; Mtx frame; } Owner;
typedef struct { u8 pad00[0x80]; Mtx parent; u8 padc0[0x18]; s32 owner; } Model;

/* World matrix for a model placed at `where`: scale, turn, move to pos, then the parent's matrix. */
void func_002BF4D0(const Model *self, Mtx *out, const Placement *where) {
    Placement at;
    Mtx rot;
    Mtx world;
    union { ps2_u128 q; f32 f[4]; } turn;
    union { f32 f[16]; Mtx m; } scale;

    at = *where;
    at.turn = turn.q = quat_normalize(at.turn);
    mtx_from_quat(&rot, turn.q);
    mtx_scale(scale.f, at.scale);
    mtx_mul(&rot, &scale.m, &rot);
    set_pos((f32 *)(void *)&rot, at.pos);
    mtx_mul(&world, &rot, &self->parent);
    mtx_mul(out, &((const Owner *)PS2_PTR(self->owner))->frame, &world);
}
