#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c03d0(s32 node);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

typedef struct { ps2_u128 row[4]; } MtxQ;
typedef union { MtxQ q; f32 m[16]; } Mtx;

typedef struct {
    s32 pad00[2];
    s32 count; /* 0x08 */
    s32 nodes; /* 0x0c: 64-byte entries, node address first */
    s32 view;  /* 0x10: matrix */
} NodeList;

/* out = a * b, row by row. */
static __inline__ void mtx_mul(MtxQ *out, const MtxQ *a, const MtxQ *b) {
    ps2_u128 a0 = a->row[0], a1 = a->row[1], a2 = a->row[2], a3 = a->row[3];
    ps2_u128 b0 = b->row[0], b1 = b->row[1], b2 = b->row[2], b3 = b->row[3];
    PS2_VU0J_MATMUL_ROW_IP_V(a0, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a1, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a2, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a3, b0, b1, b2, b3);
    out->row[0] = a0;
    out->row[1] = a1;
    out->row[2] = a2;
    out->row[3] = a3;
}

static __inline__ void mtx_copy(Mtx *out, const Mtx *a) {
    out->m[0] = a->m[0]; out->m[1] = a->m[1]; out->m[2] = a->m[2]; out->m[3] = a->m[3];
    out->m[4] = a->m[4]; out->m[5] = a->m[5]; out->m[6] = a->m[6]; out->m[7] = a->m[7];
    out->m[8] = a->m[8]; out->m[9] = a->m[9]; out->m[10] = a->m[10]; out->m[11] = a->m[11];
    out->m[12] = a->m[12]; out->m[13] = a->m[13]; out->m[14] = a->m[14]; out->m[15] = a->m[15];
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Writes the z axis (row 2) of a node's matrix * its parent's * the view's, or (0, 0, 1) for a bad index. */
void func_002E1070(const NodeList *self, s32 idx, ps2_u128 *out) {
    Mtx world;
    Mtx copy;
    MtxQ first;
    MtxQ product;

    if (idx >= 0 && idx < self->count) {
        s32 node = S32_AT((idx << 6) + self->nodes, 0);
        s32 local = S32_AT(node, 0xd8);
        s32 parent = av1_fn_002c03d0(node);

        mtx_mul(&product, (const MtxQ *)PS2_PTR(local), (const MtxQ *)PS2_PTR(parent));
        first = product;
        mtx_mul(&product, &first, (const MtxQ *)PS2_PTR(self->view));
        copy.q = product;
        mtx_copy(&world, &copy);
        *out = vec_make(world.m[8], world.m[9], world.m[10]);
    } else {
        *out = vec_make(0.0f, 0.0f, 1.0f);
    }
}
