#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s16 this_delta;
    s16 index;
    s32 fn;
} VSlot;

typedef struct {
    ps2_u128 rows[4];
} Mat4;

#define VSLOT(self, off) ((VSlot *)PS2_PTR(*(s32 *)PS2_PTR((self) + 0x1a0) + (off)))

static __inline__ f32 vec_x(const ps2_u128 *v) {
    f32 x;
    PS2_MMI_W0_F(x, *v);
    return x;
}

static __inline__ f32 vec_y(const ps2_u128 *v) {
    f32 y;
    PS2_MMI_PROT3W_W1_NV(y, *v);
    return y;
}

/* The corner type's constructor does nothing, so only the loop over the array is left. */
static __inline__ ps2_u128 *construct_corners(ps2_u128 *corners, s32 count) {
    s32 left;
    for (left = count - 1; left != -1; left--) {
    }
    return corners;
}

/* The result is a one-byte bool; callers test its low byte. */
static __inline__ s32 is_less(f32 a, f32 b) {
    return a < b;
}

/* Finds the 2D bounds of the object's four corners after its own transform. */
void func_00341618(s32 self, f32 *min_x, f32 *min_y, f32 *max_x, f32 *max_y) {
    Mat4 transform;
    ps2_u128 corners[4];
    ps2_u128 *points;
    s32 i;
    f32 x;
    f32 y;

    PS2_CALLFN(void, (Mat4 *, s32), VSLOT(self, 0x228)->fn)(&transform, self + VSLOT(self, 0x228)->this_delta);
    points = construct_corners(corners, 4);
    PS2_CALLFN(void, (s32, Mat4 *, ps2_u128 *), VSLOT(self, 0x218)->fn)(self + VSLOT(self, 0x218)->this_delta, &transform, points);

    x = vec_x(&corners[0]);
    y = vec_y(&corners[0]);
    *max_x = x;
    *min_x = x;
    *max_y = y;
    *min_y = y;
    for (i = 1; i < 4; i++) {
        if (is_less(vec_x(&corners[i]), *min_x) & 0xff) {
            *min_x = vec_x(&corners[i]);
        }
        if (is_less(vec_y(&corners[i]), *min_y) & 0xff) {
            *min_y = vec_y(&corners[i]);
        }
        if (is_less(*max_x, vec_x(&corners[i])) & 0xff) {
            *max_x = vec_x(&corners[i]);
        }
        if (is_less(*max_y, vec_y(&corners[i])) & 0xff) {
            *max_y = vec_y(&corners[i]);
        }
    }
}
