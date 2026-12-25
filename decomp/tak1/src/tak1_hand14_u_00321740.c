#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00415ba8[];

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

static __inline__ ps2_u128 vec_zero(void) {
    ps2_u128 v;
    PS2_MMI_ZERO_NV(v);
    return v;
}

static __inline__ void vec3_set(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* Constructor of a rider: something that moves along a path. */
s32 func_00321740(Rider *self) {
    self->cruise_speed = 0.0f;
    self->vtable = PS2_ADDR(av1_g_00415ba8);
    self->owner = 0;
    self->path = 0;
    self->unk8 = 0;
    self->unkc = 0;
    self->distance = 0.0f;
    self->wrapped = 0;
    self->at_end = 0;
    self->keeps_orientation = 0;
    self->turns_back = 1;
    self->faces_movement = 1;
    self->is_plain = 0;
    self->drops_on_ground = 0;
    vec3_set(self->turn, 0.0f, 0.0f, 0.0f);
    self->turn[3] = 1.0f;
    self->speed = 1.0f;
    self->wanted_speed = 1.0f;
    self->cruise_speed = 1.0f;
    self->acceleration = 1.0f;
    self->radius = 0.0f;
    self->state = 0;
    self->waited = 0.0f;
    self->position = vec_zero();
    self->friction = 1.0f;
    self->direction = vec_zero();
    return PS2_ADDR(self);
}
