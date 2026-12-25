#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad_00[0x40]; ps2_u128 position; } Owner;
typedef struct {
    s32 owner;           /* 0x00: Owner */
    u8 pad_04[0xc];
    ps2_u128 position;   /* 0x10 */
    u8 pad_20[0x65];
    u8 unk_85;           /* 0x85 */
    u8 pad_86;
    u8 unk_87;           /* 0x87 */
} Marker;

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) { PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle); }
static __inline__ void set_rotation_y(f32 m[3][3], f32 angle) {
    f32 s, c;
    sine_cosine(angle, &s, &c);
    m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s;
    m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f;
    m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c;
}
/* v turned about the y axis by a rotation made by set_rotation_y. */
static __inline__ ps2_u128 rotate_y(f32 m[3][3], ps2_u128 v) {
    return vec(lane_x(v) * m[0][0] + lane_z(v) * m[2][0], lane_y(v), lane_x(v) * m[0][2] + lane_z(v) * m[2][2]);
}
/* v moved up. */
static __inline__ ps2_u128 raised(ps2_u128 v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(add, y, x, k, k, v);
    PS2_VU0J_VBCK_VF0(add, x, y, v, k);
    return v;
}

/* Places the marker half a unit above its owner, `distance` away in the direction `angle`. */
extern "C" void func_00320988(Marker *self, f32 angle, f32 distance) {
    f32 turn[3][3];
    set_rotation_y(turn, angle);
    ps2_u128 offset = rotate_y(turn, vec(0.0f, 0.0f, distance));
    self->position = ((const Owner *)PS2_PTR(self->owner))->position;
    self->position = raised(self->position, 0.5f);
    self->position = add(self->position, offset);
    self->unk_85 = 1;
    self->unk_87 = 1;
}
