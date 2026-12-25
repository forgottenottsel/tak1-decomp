#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    ps2_u128 normal;
    f32 distance;           /* 0x10 */
    u32 pad14[3];
} Plane;

typedef struct {
    Plane local[8];
    Plane planes[8];        /* 0x100 */
    ps2_u128 corners[12];   /* 0x200: four each at the near, far and horizon depth */
    u8 pad2c0[0x30];
    u8 limited;             /* 0x2f0: plane 6 cuts the depth short */
} Frustum;

extern f32 av1_fn_0037cb40(f32 angle); /* tanf */
extern f32 av1_fn_0037c878(f32 slope); /* atanf */
extern void av1_fn_0028a3b8(void *view, const void *placement, f32 a, f32 b);
extern const f32 av1_g_0042b848; /* a quarter turn */
extern const f32 av1_g_0042b860; /* radians in a degree */

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_MOVE_NV(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ f32 minus_x(ps2_u128 v) { ps2_u128 n; f32 r; PS2_VU0J_VBC_VF0(sub, x, x, n, v); PS2_VU0J_QMFC2(r, n); return r; }
static __inline__ f32 minus_y(ps2_u128 v) { ps2_u128 n; f32 r; PS2_VU0J_VBC_VF0(sub, y, x, n, v); PS2_VU0J_QMFC2(r, n); return r; }
static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }

/* The four corners of the view at one depth. */
static __inline__ void set_corners(Frustum *view, s32 first, f32 slope_x, f32 slope_y, f32 depth) {
    ps2_u128 corner = vector(slope_x * depth, slope_y * depth, depth);
    view->corners[first] = corner;
    view->corners[first + 1] = vector(minus_x(corner), lane_y(corner), lane_z(corner));
    view->corners[first + 2] = vector(minus_x(corner), minus_y(corner), lane_z(corner));
    view->corners[first + 3] = vector(lane_x(corner), minus_y(corner), lane_z(corner));
}

/* Sets the planes and corners of a view from its depth range, its opening angle in degrees and the shape of the screen. */
void func_0028A0A8(Frustum *view, const void *placement, f32 near_depth, f32 far_depth, f32 a, f32 b, f32 degrees, f32 aspect) {
    f32 half = degrees * 0.5f * av1_g_0042b860;
    f32 half_across, angle, across_angle, slope_x, slope_y;
    s32 far_plane;
    ps2_u128 normal;

    view->local[0].normal = vector(0.0f, 0.0f, 1.0f);
    view->local[0].distance = near_depth;
    view->local[1].normal = vector(0.0f, 0.0f, -1.0f);
    view->local[1].distance = -far_depth;
    angle = av1_g_0042b848 - half;
    normal = vector(0.0f, sine(angle), cosine(angle));
    view->local[2].normal = normal;
    view->local[2].distance = 0.0f;
    view->local[3].normal = vector(0.0f, minus_y(normal), lane_z(normal));
    view->local[3].distance = 0.0f;
    half_across = av1_fn_0037c878(av1_fn_0037cb40(half) * aspect);
    across_angle = av1_g_0042b848 - half_across;
    normal = vector(sine(across_angle), 0.0f, cosine(across_angle));
    view->local[4].normal = normal;
    view->local[4].distance = 0.0f;
    view->local[5].normal = vector(minus_x(normal), 0.0f, lane_z(normal));
    view->local[5].distance = 0.0f;
    av1_fn_0028a3b8(view, placement, a, b);
    slope_y = av1_fn_0037cb40(half);
    slope_x = av1_fn_0037cb40(half_across);
    far_plane = view->limited ? 6 : 1;
    set_corners(view, 0, slope_x, slope_y, -near_depth);
    set_corners(view, 4, slope_x, slope_y, view->local[far_plane].distance);
    set_corners(view, 8, slope_x, slope_y, -10000.0f);
}
