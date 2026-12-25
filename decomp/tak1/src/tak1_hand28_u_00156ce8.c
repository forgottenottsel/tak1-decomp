/* Built with -fno-regmove, as its neighbours 0x156b68 and 0x159f20: with register merging gcc drops the vmove before the lane
 * writes. No promoted function between 0x1517a8 and 0x1842d0 breaks with the flag, so none in this file does. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 row[4]; } Matrix;
typedef struct { u8 pad00[8]; s32 count; s32 matrices; } Skeleton;
typedef struct { s32 skeleton; } Animation;
typedef struct { u8 pad00[0x40]; ps2_u128 pos; u8 pad50[0x6c]; s32 animation; u8 padc0[0x3d8]; s32 owner; } Actor;

extern u8 av1_g_0042cdf0[8];
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern void av1_fn_00190108(const void *position, const void *velocity, s32 owner, s32 sort, f32 speed);


static __inline__ ps2_u128 vec_splat(f32 s) { ps2_u128 k; PS2_VU0J_QMTC2(k, s); return k; }
static __inline__ ps2_u128 x_add(ps2_u128 v, f32 d) {
    ps2_u128 r;
    PS2_VU0J_VBC(add, x, x, r, v, vec_splat(d));
    return r;
}
static __inline__ ps2_u128 y_sub(ps2_u128 v, f32 d) {
    ps2_u128 r;
    PS2_VU0J_VBC(sub, x, y, r, v, vec_splat(d));
    PS2_VU0J_VBC_VF0(add, y, x, r, r);
    return r;
}
static __inline__ ps2_u128 z_add(f32 d, ps2_u128 v) {
    ps2_u128 r = vec_splat(d);
    PS2_VU0J_VBC(add, z, x, r, r, v);
    return r;
}
static __inline__ void set_x(ps2_u128 *v, ps2_u128 x) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, x, x, r, x); *v = r; }
static __inline__ void set_y(ps2_u128 *v, ps2_u128 y) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, x, y, r, y); *v = r; }
static __inline__ void set_z(ps2_u128 *v, ps2_u128 z) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, x, z, r, z); *v = r; }

static __inline__ ps2_u128 matrix_position(const Matrix *m) { return m->row[3]; }
static __inline__ const Matrix *bone_matrix(const Skeleton *s, s32 bone) { return (const Matrix *)PS2_PTR(s->matrices) + bone; }

/* Fires a number of shots from the last bone, or from beside the actor when it has no skeleton. */
void func_00156CE8(const Actor *self, s32 count, const void *speed) {
    s32 i;
    for (i = 0; i < count; i++) {
        ps2_u128 pos;
#if !defined(__mips__)
        pos = PS2_U128_ZERO; /* retail leaves w unset */
#endif
        if (self->animation) {
            const Skeleton *skeleton = PS2_PTR(((const Animation *)PS2_PTR(self->animation))->skeleton);
            pos = matrix_position(bone_matrix(skeleton, skeleton->count - 1));
        } else {
            f32 side = 0.0f;
            if (av1_fn_002c5f90(av1_g_0042cdf0, 0.0f, 1.0f) < 0.5f) side = -1.0f;
            set_x(&pos, x_add(self->pos, av1_fn_002c5f90(av1_g_0042cdf0, 0.5f, 1.5f) * side));
            if (av1_fn_002c5f90(av1_g_0042cdf0, 0.0f, 1.0f) < 0.5f) side = -1.0f;
            set_z(&pos, z_add(av1_fn_002c5f90(av1_g_0042cdf0, 0.5f, 1.5f) * side, self->pos));
            set_y(&pos, y_sub(self->pos, 1.0f));
        }
        av1_fn_00190108(&pos, speed, self->owner, -1, 10.0f);
    }
}
