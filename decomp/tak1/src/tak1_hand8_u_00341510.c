#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    ps2_u128 row[4];
} Mat44_341510;

/* GCC 2.x virtual-table entry: this-adjustment, then the function. */
typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} VEntry_341510;

typedef struct {
    u8 pad_000[0x220];
    VEntry_341510 local_matrix;
    VEntry_341510 world_matrix;
} VTable_341510;

typedef struct {
    s32 parent;
    u8 pad_004[0x19c];
    s32 vtable;
} Node_341510;

#define NODE_MATRIX(node, slot) \
    PS2_CALLFN(Mat44_341510, (s32), ((VTable_341510 *)PS2_PTR((node)->vtable))->slot.fn) \
    (PS2_ADDR(node) + ((VTable_341510 *)PS2_PTR((node)->vtable))->slot.delta)

static __inline__ Mat44_341510 mat44_mul(const Mat44_341510 *a, const Mat44_341510 *b) {
    ps2_u128 r1 = a->row[1], r2 = a->row[2], r3 = a->row[3], r0 = a->row[0];
    ps2_u128 m0 = b->row[0], m1 = b->row[1], m2 = b->row[2], m3 = b->row[3];
    Mat44_341510 out;

    PS2_VU0J_MATMUL_ROW_IP_V(r0, m0, m1, m2, m3);
    PS2_VU0J_MATMUL_ROW_IP_V(r1, m0, m1, m2, m3);
    PS2_VU0J_MATMUL_ROW_IP_V(r2, m0, m1, m2, m3);
    PS2_VU0J_MATMUL_ROW_IP_V(r3, m0, m1, m2, m3);
    out.row[0] = r0;
    out.row[1] = r1;
    out.row[2] = r2;
    out.row[3] = r3;
    return out;
}

/* World matrix of a scene node: its local matrix, times the parent's world matrix if it has a parent. */
Mat44_341510 func_00341510(Node_341510 *self) {
    if (self->parent == 0) {
        return NODE_MATRIX(self, local_matrix);
    } else {
        Mat44_341510 local = NODE_MATRIX(self, local_matrix);
        Node_341510 *parent = (Node_341510 *)PS2_PTR(self->parent);
        Mat44_341510 world = NODE_MATRIX(parent, world_matrix);

        return mat44_mul(&local, &world);
    }
}
