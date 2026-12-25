#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002d46a8(s32);

typedef struct {
    s32 owner;
    s32 path;
    s32 unk8;
    s32 unkc;
    f32 distance;           /* 0x10 */
    u8 unk14[4];
    f32 cruise_speed;       /* 0x18 */
    f32 wanted_speed;
    f32 speed;
    f32 acceleration;
    f32 friction;           /* 0x28 */
    u8 unk2c[4];
    ps2_u128 direction;     /* 0x30 */
    ps2_u128 position;      /* 0x40 */
    f32 turn[4];            /* 0x50: a rotation, as (x, y, z, w) */
    f32 radius;             /* 0x60 */
    u8 unk64[8];
    f32 waited;             /* 0x6c */
    s32 state;              /* 0x70 */
    u8 wrapped;             /* 0x74 */
    u8 at_end;
    u8 keeps_orientation;
    u8 turns_back;
    u8 faces_movement;      /* 0x78 */
    u8 is_plain;
    u8 drops_on_ground;
    u8 unk7b;
    s32 vtable;             /* 0x7c */
} Rider;

static __inline__ void vec_set(ps2_u128 *out, f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    *out = v;
}

static __inline__ void vec_lower_y(ps2_u128 *v, f32 by) {
    ps2_u128 r = *v;
    ps2_u128 s, y;
    PS2_VU0J_QMTC2(s, by);
    PS2_VU0J_VBC(sub, x, y, y, r, s);
    PS2_VU0J_VBC_VF0(add, y, x, y, y);
    PS2_VU0J_VBCK_VF0(add, x, y, r, y);
    *v = r;
}

/* Lowers a rider by what its path asks for, and returns its up direction. */
ps2_u128 func_00321C10(Rider *self) {
    ps2_u128 up;

    vec_set(&up, 0.0f, 1.0f, 0.0f);
    if (!self->is_plain && self->drops_on_ground) {
        vec_lower_y(&self->position, av1_fn_002d46a8(self->path));
    }
    return up;
}
