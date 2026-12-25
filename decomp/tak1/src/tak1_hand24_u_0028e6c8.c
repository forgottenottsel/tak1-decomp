#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cdc8(f32, f32);
extern f32 av1_g_0042cdb8;
extern u8 av1_g_70002300[];
extern u8 av1_g_70002380[];

typedef struct { ps2_u128 q[4]; } MtxQ;
typedef union { MtxQ q; f32 m[16]; } Mtx;
typedef struct { u8 pad00[0x10]; Mtx world; } Node;
typedef struct { f32 s, c; } SineCosine;

/* Scratchpad work area. */
#define CAMERA ((const MtxQ *)(const void *)av1_g_70002300)
#define RESULT ((Mtx *)(void *)av1_g_70002380)

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ void set_position(Mtx *out, ps2_u128 pos) {
    f32 y, z;
    PS2_MMI_PEXTUW_Z_W2_NV(z, pos);
    PS2_MMI_PROT3W_W1_NV(y, pos);
    PS2_MMI_SW_W0(&out->m[12], pos);
    out->m[13] = y;
    out->m[14] = z;
}

static __inline__ ps2_u128 transform_point(ps2_u128 p, const MtxQ *m) {
    ps2_u128 r0 = m->q[0], r1 = m->q[1], r2 = m->q[2], r3 = m->q[3], r;
    PS2_VU0J_MATMUL_POINT_H(r, p, r0, r1, r2, r3);
    return r;
}

static __inline__ void mtx_mul(MtxQ *out, const MtxQ *a, const MtxQ *b) {
    ps2_u128 a0 = a->q[0], a1 = a->q[1], a2 = a->q[2], a3 = a->q[3];
    ps2_u128 b0 = b->q[0], b1 = b->q[1], b2 = b->q[2], b3 = b->q[3];
    PS2_VU0J_MATMUL_ROW_IP_V(a0, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a1, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a2, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a3, b0, b1, b2, b3);
    out->q[0] = a0;
    out->q[1] = a1;
    out->q[2] = a2;
    out->q[3] = a3;
}

static __inline__ void rotation_y(Mtx *out, f32 s, f32 c) {
    out->m[0] = c; out->m[1] = 0.0f; out->m[2] = -s; out->m[3] = 0.0f;
    out->m[4] = 0.0f; out->m[5] = 1.0f; out->m[6] = 0.0f; out->m[7] = 0.0f;
    out->m[8] = s; out->m[9] = 0.0f; out->m[10] = c; out->m[11] = 0.0f;
    out->m[12] = 0.0f; out->m[13] = 0.0f; out->m[14] = 0.0f; out->m[15] = 1.0f;
}

static __inline__ f32 minus_x(ps2_u128 v) { f32 r; ps2_u128 n; PS2_VU0J_VBC_VF0(sub, x, x, n, v); PS2_VU0J_QMFC2(r, n); return r; }
static __inline__ f32 minus_z(ps2_u128 v) { f32 r; ps2_u128 n; PS2_VU0J_VBC_VF0(sub, z, x, n, v); PS2_VU0J_QMFC2(r, n); return r; }
/* Builds the node's camera-space matrix turned about y to face the viewer, keeping the node's position. */
void func_0028E6C8(Node *self) {
    const Mtx *world = &self->world;
    ps2_u128 pos = vec_make(world->m[12], world->m[13], world->m[14]);
    ps2_u128 view = transform_point(pos, CAMERA);
    f32 angle = av1_g_0042cdb8 + av1_fn_0037cdc8(minus_x(view), minus_z(view));
    SineCosine turn;
    /* VU0 microprogram at 0xd0: sine and cosine of an angle. */
    PS2_VU0J_MICRO2(turn.s, turn.c, 0xd0, angle);
    rotation_y(RESULT, turn.s, turn.c);
    mtx_mul(&RESULT->q, &world->q, &RESULT->q);
    set_position(RESULT, pos);
}
