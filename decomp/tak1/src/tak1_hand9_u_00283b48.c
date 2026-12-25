#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00289908(s32 box, s32 matrix_box, s32 matrix);
extern ps2_u128 av1_fn_002896f0(s32 box);

typedef struct {
    u8 pad0[0x50];
    OpenTakVec3 center; /* 0x50 */
    f32 radius;         /* 0x5c */
    OpenTakVec3 min;    /* 0x60 */
} Bounds;

/* Stores the centre of a box, which comes back in one 128-bit register. */
static __inline__ void box_center(OpenTakVec3 *out, s32 box) {
    ps2_u128 q = av1_fn_002896f0(box);
    f32 y;
    f32 z;
    PS2_MMI_SW_W0(&out->x, q);
    PS2_MMI_PROT3W_W1_NV(y, q);
    out->y = y;
    PS2_MMI_PEXTUW_Z_W2_NV(z, q);
    out->z = z;
}

static __inline__ void vec_set(OpenTakVec3 *out, f32 x, f32 y, f32 z) {
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void vec_sub(OpenTakVec3 *out, const OpenTakVec3 *a, const OpenTakVec3 *b) {
    *out = *a;
    vec_set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static __inline__ f32 vec_length(const OpenTakVec3 *v) {
    OpenTakVec3 squares;
    const f32 *sq = &squares.x;
    f32 length;
    vec_set(&squares, v->x * v->x, v->y * v->y, v->z * v->z);
    PS2_FPU_SQRT_S(length, sq[0] + sq[1] + sq[2]);
    return length;
}

/* Updates an instance's world box from its model's box, then the sphere around it. */
void func_00283B48(s32 model, s32 inst) {
    Bounds *bounds = (Bounds *)PS2_PTR(inst);
    OpenTakVec3 half;

    av1_fn_00289908(model + 0x14, inst + 0x60, inst + 0x10);
    box_center(&bounds->center, inst + 0x60);
    vec_sub(&half, &bounds->center, &bounds->min);
    bounds->radius = vec_length(&half);
}
