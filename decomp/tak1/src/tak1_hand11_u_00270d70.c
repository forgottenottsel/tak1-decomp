#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002b2640(s32 mode, s32 type, s32 group, s32 flags, const void *corners, const void *texture, const void *colour, u32 mask);
extern void av1_fn_002b2cd8(s32 mesh);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct { f32 x, y; } Vec2;

/* The element types' constructors do nothing, so only the loops over the arrays are left. */
static __inline__ ps2_u128 *construct_corners(ps2_u128 *corners, s32 count) {
    s32 left;
    for (left = count - 1; left != -1; left--) {
    }
    return corners;
}
static __inline__ Vec2 *construct_points(Vec2 *points, s32 count) {
    s32 left;
    for (left = count - 1; left != -1; left--) {
    }
    return points;
}

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ void vec3_set(ps2_u128 *out, f32 x, f32 y, f32 z) { *out = vec3(x, y, z); }
static __inline__ void vec2_set(Vec2 *out, f32 x, f32 y) {
    out->x = x;
    out->y = y;
}

/* Creates a black unit quad that shows the middle 1/32 of its texture. */
void func_00270D70(s32 self, s32 mode) {
    u8 colours[16];
    ps2_u128 corners[4];
    Vec2 middle, half;
    Vec2 texture[4];

    av1_fn_00380e38(colours, 0, sizeof(colours));
    construct_corners(corners, 4);
    vec3_set(&corners[0], 0.0f, 0.0f, 0.0f);
    vec3_set(&corners[1], 1.0f, 0.0f, 0.0f);
    vec3_set(&corners[2], 1.0f, 1.0f, 0.0f);
    vec3_set(&corners[3], 0.0f, 1.0f, 0.0f);
    vec2_set(&middle, 0.5f, 0.5f);
    vec2_set(&half, 0.015625f, 0.015625f);
    construct_points(texture, 4);
    vec2_set(&texture[0], middle.x - half.x, middle.y - half.y);
    vec2_set(&texture[1], middle.x + half.x, middle.y - half.y);
    vec2_set(&texture[2], middle.x + half.x, middle.y + half.y);
    vec2_set(&texture[3], middle.x - half.x, middle.y + half.y);
    *(s32 *)PS2_PTR(self + 0x44) = av1_fn_002b2640(mode, 0x46, 0x8000, 0x120, corners, texture, colours, 0xffffffffU);
    av1_fn_002b2cd8(*(s32 *)PS2_PTR(self + 0x44));
}
