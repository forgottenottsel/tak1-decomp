#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern f32 av1_fn_002be0f8(s32 stream, s32 name);
extern void av1_fn_002bdfe0(s32 stream, s32 name, f32 value);
void func_0030B2F8(s32 stream, s32 name);
}

typedef struct { f32 m[3][3]; } Axes;

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 word_x(ps2_u128 v) { f32 x; PS2_MMI_W0_MOVE_NV(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) { PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle); }

/* The axes after a turn about x, then y, then z */
static __inline__ void set_rotation(Axes *to, ps2_u128 angles) {
    f32 sx, cx, sy, cy, sz, cz;
    sine_cosine(word_x(angles), &sx, &cx);
    sine_cosine(lane_y(angles), &sy, &cy);
    sine_cosine(lane_z(angles), &sz, &cz);
    to->m[0][0] = cy * cz;
    to->m[0][1] = sz;
    to->m[0][2] = -sy * cz;
    to->m[1][0] = -cx * cy * sz + sx * sy;
    to->m[1][1] = cx * cz;
    to->m[1][2] = cx * sy * sz + sx * cy;
    to->m[2][0] = sx * cy * sz + cx * sy;
    to->m[2][1] = -sx * cz;
    to->m[2][2] = -sx * sy * sz + cx * cy;
}
static __inline__ ps2_u128 rotated(ps2_u128 v, const Axes *a) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vector(x * a->m[0][0] + y * a->m[1][0] + z * a->m[2][0], x * a->m[0][1] + y * a->m[1][1] + z * a->m[2][1],
                  x * a->m[0][2] + y * a->m[1][2] + z * a->m[2][2]);
}
static __inline__ ps2_u128 with_x(ps2_u128 v, f32 x) { PS2_VU0J_SETI_K(x, v, x); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 z) { PS2_VU0J_SETI_K(z, v, z); return v; }
static __inline__ ps2_u128 read_vector(ps2_u128 v, s32 stream, s32 name) {
    const ps2_u128 only_z = with_z(v, av1_fn_002be0f8(stream, name)); /* z comes first */
    const ps2_u128 y_and_z = with_y(only_z, av1_fn_002be0f8(stream, name));
    return with_x(y_and_z, av1_fn_002be0f8(stream, name));
}
static __inline__ void write_vector(s32 stream, s32 name, ps2_u128 v) {
    av1_fn_002bdfe0(stream, name, lane_x(v));
    av1_fn_002bdfe0(stream, name, lane_y(v));
    av1_fn_002bdfe0(stream, name, lane_z(v));
}

/* Script function: takes the three angles of a turn and a vector, and gives back the vector turned. */
void func_0030B2F8(s32 stream, s32 name) {
    ps2_u128 v, angles;
    Axes axes;
#if !defined(__mips__)
    v = PS2_U128_ZERO;
    angles = PS2_U128_ZERO;
#endif
    angles = read_vector(angles, stream, name);
    v = read_vector(v, stream, name);
    set_rotation(&axes, angles);
    write_vector(stream, name, rotated(v, &axes));
}
