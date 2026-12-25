#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002bfc70(void *);
extern s32 av1_fn_002c03d0(s32 node);

typedef struct { ps2_u128 row[4]; } MtxQ;
typedef union { MtxQ q; f32 m[16]; } Mtx;

typedef struct {
    u8 pad_00[0x94];
    f32 centre[3];      /* 0x94 */
    f32 corner[3];      /* 0xa0 */
} Shape;

typedef struct {
    u8 pad_00[0xd8];
    s32 shape;          /* 0xd8 */
} Node;

typedef struct {
    s32 node;
    u8 pad_04[0x2c];
    ps2_u128 position;  /* 0x30 */
} Joint;

typedef struct {
    u8 pad_00[8];
    s32 count;          /* 0x08 */
    s32 joints;         /* 0x0c: Joint[count] */
    s32 view;           /* 0x10: matrix */
    u8 pad_14[0xc];
    ps2_u128 low;       /* 0x20: bounding box */
    ps2_u128 high;      /* 0x30 */
} Skeleton;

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

/* A point moved by a matrix. */
static __inline__ ps2_u128 mtx_point(const Mtx *a, const f32 *p) {
    f32 x = p[0] * a->m[0] + p[1] * a->m[4] + p[2] * a->m[8] + a->m[12];
    f32 y = p[0] * a->m[1] + p[1] * a->m[5] + p[2] * a->m[9] + a->m[13];
    f32 z = p[0] * a->m[2] + p[1] * a->m[6] + p[2] * a->m[10] + a->m[14];
    return vec_make(x, y, z);
}

static __inline__ ps2_u128 vec_min(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(mini, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_max(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(max, xyzw, r, a, b);
    return r;
}

static __inline__ void box_add(Skeleton *self, const ps2_u128 *point) {
    self->low = vec_min(*point, self->low);
    self->high = vec_max(*point, self->high);
}

#define JOINTS(self) ((Joint *)PS2_PTR((self)->joints))
#define SHAPE(n) ((const Shape *)PS2_PTR(((const Node *)PS2_PTR(n))->shape))

/* Places every joint of a skeleton and measures the box around them. */
void func_002DFC00(Skeleton *self) {
    Mtx world;
    Mtx copy;
    MtxQ product;
    s32 i;

    mtx_mul(&product, (const MtxQ *)PS2_PTR(av1_fn_002c03d0(JOINTS(self)[0].node)), (const MtxQ *)PS2_PTR(self->view));
    copy.q = product;
    mtx_copy(&world, &copy);

    av1_fn_002bfc70(PS2_PTR(JOINTS(self)[1].node));
    JOINTS(self)[0].position = mtx_point(&world, SHAPE(JOINTS(self)[1].node)->centre);
    self->low = JOINTS(self)[0].position;
    self->high = JOINTS(self)[0].position;
    JOINTS(self)[1].position = mtx_point(&world, SHAPE(JOINTS(self)[1].node)->corner);
    box_add(self, &JOINTS(self)[1].position);
    for (i = 2; i < self->count; i++) {
        av1_fn_002bfc70(PS2_PTR(JOINTS(self)[i].node));
        JOINTS(self)[i].position = mtx_point(&world, SHAPE(JOINTS(self)[i].node)->corner);
        box_add(self, &JOINTS(self)[i].position);
    }
}
