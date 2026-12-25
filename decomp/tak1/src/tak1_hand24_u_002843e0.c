#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad_00[8];
    s32 offset;          /* 0x08: Vec3 */
} Source;

typedef struct {
    u8 pad_00[8];
    f32 half_width;      /* 0x08 */
    f32 half_height;     /* 0x0c */
    u8 pad_10[0x30];
    f32 x_scale;         /* 0x40 */
    f32 y_scale;         /* 0x44 */
} Range;

typedef struct {
    f32 x, y;
} Point;

/* A vector that need not be aligned, as a quadword. */
static __inline__ ps2_u128 load_vector(const Vec3 *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, at);
    return v;
}

static __inline__ f32 lane_x(ps2_u128 v) {
    f32 x;
    PS2_MMI_W0_F(x, v);
    return x;
}

static __inline__ f32 lane_y(ps2_u128 v) {
    f32 y;
    PS2_MMI_PROT3W_W1_NV(y, v);
    return y;
}

static __inline__ f32 magnitude(f32 x) {
    f32 r;
    PS2_FPU_ABS_S(r, x);
    return r;
}

/* Limits a value to 0..1. */
static __inline__ f32 clamp_unit(f32 x) {
    f32 r;
    PS2_FPU_MAX_S(r, x, 0.0f);
    PS2_FPU_MIN_S(r, r, 1.0f);
    return r;
}

/* Maps 0 to minus `extent` and 1 to plus `extent`. */
static __inline__ f32 spread(f32 part, f32 extent) {
    return 2.0f * (part * 0.5f * extent) - extent;
}

/* Turns the size of an offset into a point between minus and plus half the width and height. */
void func_002843E0(void *self, const Source *source, const Range *range, Point *out) {
    ps2_u128 offset;
    f32 x, y;

    (void)self;
    offset = load_vector((const Vec3 *)PS2_PTR(source->offset));
    x = clamp_unit(magnitude(lane_x(offset)) * range->x_scale);
    y = clamp_unit(magnitude(lane_y(offset)) * range->y_scale);
    out->x = spread(x, range->half_width);
    out->y = spread(y, range->half_height);
}
