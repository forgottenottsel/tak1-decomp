#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x50];
    ps2_u128 forward;   /* 0x50 */
    u8 pad_60[0x40];
    ps2_u128 matrix[4]; /* 0xa0 */
} Camera;

extern ps2_u128 av1_gp_0042c420; /* the z axis, set up at its first use */
extern s32 av1_gp_0042c430;
extern void av1_fn_0010bd88(void *self);

static __inline__ ps2_u128 vector_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ const ps2_u128 *z_axis(void) {
    if (av1_gp_0042c430 == 0) {
        av1_gp_0042c420 = vector_make(0.0f, 0.0f, 1.0f);
        av1_gp_0042c430 = 1;
    }
    return &av1_gp_0042c420;
}

/* A direction turned by a matrix. */
static __inline__ ps2_u128 matrix_turn(const ps2_u128 *row, const ps2_u128 *direction) {
    ps2_u128 turned;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ROW_MULAX_H(acc, row[0], *direction);
    PS2_VU0J_ROW_MADDAY_H(acc, row[1], *direction);
    PS2_VU0J_ROW_MADDZ_H(turned, row[2], *direction, acc);
    return turned;
}

/* Updates a camera and the direction it looks in. */
void func_0010C270(Camera *self) {
    av1_fn_0010bd88(self);
    self->forward = matrix_turn(self->matrix, z_axis());
}
