#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00332ea8(s32, void *);

typedef struct { ps2_u128 row[4]; } Mtx;

#define S32AT(o, n) (*(s32 *)PS2_PTR((o) + (n)))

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

/* World matrix of a frame's shape: the shape matrix times the parent frame's world matrix, if it has a parent. */
void func_002C0688(s32 frame, s32 out) {
    s32 parent = S32AT(frame, 0xc0);
    if (parent != 0) {
        Mtx world;
        av1_fn_00332ea8(S32AT(parent, 0xd8), &world);
        mtx_mul((Mtx *)PS2_PTR(out), (const Mtx *)PS2_PTR(S32AT(frame, 0xd8)), &world);
    } else {
        const f32 *src = (const f32 *)PS2_PTR(S32AT(frame, 0xd8));
        f32 *dst = (f32 *)PS2_PTR(out);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
        dst[8] = src[8];
        dst[9] = src[9];
        dst[10] = src[10];
        dst[11] = src[11];
        dst[12] = src[12];
        dst[13] = src[13];
        dst[14] = src[14];
        dst[15] = src[15];
    }
}
