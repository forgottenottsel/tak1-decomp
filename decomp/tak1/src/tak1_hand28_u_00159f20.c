/* Built with -fno-regmove, as its neighbours 0x156b68 and 0x156ce8: with register merging gcc drops the vmove before the lane
 * writes. No promoted function between 0x1517a8 and 0x1842d0 breaks with the flag, so none in this file does. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x40]; ps2_u128 pos; } Object;
typedef struct { ps2_u128 start; ps2_u128 end; } Ray;
typedef struct { ps2_u128 pos; u8 pad10[0x20]; } Hit;

extern s32 av1_g_00428c14;
extern s32 av1_g_0042cca4;
extern s32 av1_fn_0025e228(s32 world, const void *ray, void *hit);
extern s32 av1_fn_0027b180(s32 water, const void *ray, void *hit);
extern f32 av1_fn_0027b490(s32 water, s32 index);

static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ ps2_u128 vec_splat(f32 s) { ps2_u128 k; PS2_VU0J_QMTC2(k, s); return k; }
static __inline__ void raise_point(ps2_u128 *point, f32 height) {
    ps2_u128 pos = *point;
    ps2_u128 y = vec_splat(height);
    PS2_VU0J_VBC(add, y, x, y, y, pos);
    PS2_VU0J_VBCK_VF0(add, x, y, pos, y);
    *point = pos;
}
static __inline__ void lower_point(ps2_u128 *point, f32 height) {
    ps2_u128 pos = *point;
    ps2_u128 y = vec_splat(height);
    PS2_VU0J_VBC(sub, x, y, y, pos, y);
    PS2_VU0J_VBC_VF0(add, y, x, y, y);
    PS2_VU0J_VBCK_VF0(add, x, y, pos, y);
    *point = pos;
}

/* Height of the ground, or of the water surface when there is no ground, straight below or above an object. */
f32 func_00159F20(const Object *self) {
    Hit hit;
    Ray ray;
    s32 found = 0;
    s32 water = -1;
    f32 y;
    ray.start = self->pos;
    ray.end = self->pos;
    raise_point(&ray.start, 1000.0f);
    lower_point(&ray.end, 1000.0f);
    if (av1_fn_0025e228(av1_g_00428c14, &ray, &hit) || (water = av1_fn_0027b180(av1_g_0042cca4, &ray, &hit)) != -1) found = 1;
#if !defined(__mips__)
    y = 0.0f; /* retail leaves it unset when nothing is hit */
#endif
    if (found) y = lane_y(hit.pos);
    if (water != -1) y += av1_fn_0027b490(av1_g_0042cca4, water);
    return y;
}
