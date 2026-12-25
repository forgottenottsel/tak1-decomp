#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0027b798(s32 self, ps2_u128 *world, f32 amount);

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* Shape with an axis-aligned box: minimum corner at +0x60, maximum corner at +0x6c. */
typedef struct { u8 pad_00[0x60]; f32 min[3]; f32 max[3]; } BoxShape_27b698;

static __inline__ s32 box_contains(const BoxShape_27b698 *box, ps2_u128 p) {
    s32 inside = 0;
    const f32 *lo = box->min;
    if (lo[0] <= vec_x(p)) {
        const f32 *hi = box->max;
        if (vec_x(p) <= hi[0] && lo[1] <= vec_y(p) && vec_y(p) <= hi[1] && lo[2] <= vec_z(p) && vec_z(p) <= hi[2]) {
            inside = 1;
        }
    }
    return inside;
}

static __inline__ ps2_u128 transform_point(const ps2_u128 *m, ps2_u128 p) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT(r, p, m[0], m[1], m[2], m[3]);
    return r;
}

/* If the object is active and the local point is inside its box, reports the point in world space. */
void func_0027B698(s32 self, const ps2_u128 *point, f32 amount) {
    if (*(u8 *)PS2_PTR(self + 0x1a0) != 0) {
        const BoxShape_27b698 *box = (const BoxShape_27b698 *)PS2_PTR(*(s32 *)PS2_PTR(self + 0x44));
        s32 outside = box_contains(box, *point) ^ 1;
        if (!outside) {
            ps2_u128 world = transform_point((const ps2_u128 *)PS2_PTR(self + 0x50), *point);
            av1_fn_0027b798(self, &world, amount);
        }
    }
}
