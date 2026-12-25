#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_003821d0(void *str, const char *fmt, ...);
extern s32 av1_fn_002be530(s32 self, s32 scene, void *name);
extern void av1_fn_00177e50(s32 row, s32 col, void *offset);
extern const char av1_g_00424090[];

typedef struct Actor_177ea8 {
    s32 pad00[16];
    ps2_u128 pos;    /* 0x40 */
    f32 rot[9];      /* 0x50 */
} Actor_177ea8;

/* (x, y, z) as a vector. */
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(add, xyzw, d, a, b);
    return d;
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    return d;
}

/* |v|^2 as a float. */
static __inline__ f32 vec_len2(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 bits;
    f32 sq;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(one, one, acc, d);
    PS2_VU0J_QMFC2(bits, one);
    PS2_FPU_MTC1(sq, bits);
    return sq;
}

/* A vector turned by a 3x3 matrix. */
static __inline__ ps2_u128 rot_apply(const f32 *m, const ps2_u128 *v) {
    f32 x;
    f32 y;
    f32 z;
    PS2_MMI_W0_F(x, *v);
    PS2_MMI_PROT3W_W1_NV(y, *v);
    PS2_MMI_PEXTUW_Z_W2_NV(z, *v);
    return vec_make(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

/* Finds the free egg slot ("egg<row><col>", 4 x 4) nearest to `target`; each output may be null. */
void func_00177EA8(s32 self, s32 scene, ps2_u128 *target, s32 *out_row, s32 *out_col, ps2_u128 *out_offset, f32 *out_dist2) {
    Actor_177ea8 *actor = (Actor_177ea8 *)PS2_PTR(*(s32 *)PS2_PTR(self + 200));
    f32 best = 1e10f;
    s32 row;
    s32 col;
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            u8 name[16];
            av1_fn_003821d0(name, av1_g_00424090, row, col);
            if (av1_fn_002be530(self, scene, name) == 0) {
                ps2_u128 offset;
                f32 dist2;
                av1_fn_00177e50(row, col, &offset);
                dist2 = vec_len2(vec_sub(vec_add(actor->pos, rot_apply(actor->rot, &offset)), *target));
                if (dist2 < best) {
                    best = dist2;
                    if (out_offset != 0) *out_offset = offset;
                    if (out_row != 0) *out_row = row;
                    if (out_col != 0) *out_col = col;
                    if (out_dist2 != 0) *out_dist2 = dist2;
                }
            }
        }
    }
}
