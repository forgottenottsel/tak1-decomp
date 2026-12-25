#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Matrix3;
typedef struct { u8 pad0[0x20]; ps2_u128 pivot; } Frame;
typedef struct { f32 u, v; } Uv;

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 rotate_back(const Matrix3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4] + z * m->m[7],
                    x * m->m[2] + y * m->m[5] + z * m->m[8]);
}

/* The corners and texture coordinates of a screen quad given in 512x448 pixels, cut to `part` and turned round a pivot. */
void func_0020FA58(const Frame *frame, const Matrix3 *turn, ps2_u128 *corners, Uv *uv, f32 x, f32 y, f32 width, f32 height, f32 part) {
    s32 i;
    f32 left = x * 0.001953125f;
    f32 right = (x + width) * 0.001953125f;
    f32 top = (y + height * part) * 0.002232143f;
    f32 bottom = (y + height) * 0.002232143f;
    corners[0] = vec_make(left, top, 0.0f);
    corners[1] = vec_make(right, top, 0.0f);
    corners[2] = vec_make(right, bottom, 0.0f);
    corners[3] = vec_make(left, bottom, 0.0f);
    uv[0].u = part;
    uv[0].v = 0.0f;
    uv[1].u = part;
    uv[1].v = 1.0f;
    uv[2].u = 1.0f;
    uv[2].v = 1.0f;
    uv[3].u = 1.0f;
    uv[3].v = 0.0f;
    for (i = 0; i < 4; i++) corners[i] = vec_add(rotate_back(turn, vec_sub(corners[i], frame->pivot)), frame->pivot);
}
