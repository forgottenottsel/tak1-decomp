#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x50];
    f32 matrix[9]; /* 0x50 */
    u8 pad74[0x0c];
    ps2_u128 velocity; /* 0x80 */
    ps2_u128 spin; /* 0x90 */
    u8 pada0[0x18];
    s32 physics; /* 0xb8 */
} Body;

typedef struct {
    u8 pad000[0x250];
    s32 flags; /* 0x250 */
    u8 pad254[0x134];
    f32 heading; /* 0x388 */
    u8 pad38c[0x14];
    f32 facing[9]; /* 0x3a0 */
    u8 pad3c4[0x0c];
    ps2_u128 velocity; /* 0x3d0 */
    ps2_u128 spin; /* 0x3e0 */
} Character;

typedef struct {
    s32 character;
    u8 pad0004[0xfc0];
    s32 walk_state; /* 0xfc4 */
    u8 pad0fc8[0x0c];
    s32 turn_state; /* 0xfd4 */
    f32 speed; /* 0xfd8 */
    u8 pad0fdc[0x0e];
    u8 walk_done; /* 0xfea */
    u8 turn_done; /* 0xfeb */
    u8 on_ground; /* 0xfec */
    u8 pad0fed[3];
    s32 ground; /* 0xff0 */
    s32 ground_part; /* 0xff4 */
    f32 ground_height; /* 0xff8 */
    u8 pad0ffc[4];
    ps2_u128 ground_normal; /* 0x1000 */
    u8 pad1010[0x10];
    ps2_u128 ground_point; /* 0x1020 */
    u8 pad1030;
    u8 was_on_ground; /* 0x1031 */
    u8 pad1032[2];
    s32 last_ground; /* 0x1034 */
    s32 last_ground_part; /* 0x1038 */
    f32 last_ground_height; /* 0x103c */
    ps2_u128 last_ground_point; /* 0x1040 */
    u8 pad1050[0x10];
    ps2_u128 local_facing; /* 0x1060 */
    ps2_u128 local_normal; /* 0x1070 */
    ps2_u128 local_point; /* 0x1080 */
    ps2_u128 local_velocity; /* 0x1090 */
    f32 relative_turn; /* 0x10a0 */
    f32 last_speed; /* 0x10a4 */
    u8 pad10a8[0x1d];
    u8 moved; /* 0x10c5 */
} Mover;

extern f32 av1_fn_0037cdc8(f32 x, f32 z);
extern void av1_fn_001f0a78(void *self, s32 body, ps2_u128 point, void *out);

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 xz, q;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(q, y, xz);
    return q;
}
/* Vector times a 3x3 matrix. */
static __inline__ ps2_u128 rotate(const f32 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}
/* Calls a virtual function that maps one vector to another; each table entry holds a this-adjustment and an address. */
static __inline__ ps2_u128 call_vector(s32 object, s32 slot, ps2_u128 v) {
    s32 table = *(s32 *)PS2_PTR(object);
    return PS2_CALLFN(ps2_u128, (s32, ps2_u128), *(s32 *)PS2_PTR(table + slot + 4))(object + *(s16 *)PS2_PTR(table + slot), v);
}
static __inline__ ps2_u128 zero_vector(void) { ps2_u128 q; PS2_MMI_ZERO_NV(q); return q; }

/* True when a direction does not point almost straight up or down. */
static __inline__ s32 is_level(ps2_u128 v) {
    f32 y = vec_y(v);
    return y < 0.9999f && y > -0.9999f;
}

/* Brings the ground state saved by the last frame back into world space. Returns 0 when there is no usable ground. */
s32 func_001E7538(Mover *self, ps2_u128 *point, ps2_u128 *velocity, ps2_u128 *normal, f32 *heading, f32 *turn, ps2_u128 *ground_velocity, f32 *ground_turn) {
    s32 physics = 0;
    u8 on_ground = self->was_on_ground;
    if (on_ground && self->last_ground != 0) {
        physics = ((Body *)PS2_PTR(self->last_ground))->physics;
        *normal = call_vector(physics, 0x58, self->local_normal);
        if (vec_y(*normal) < 1e-06f) {
            on_ground = 0;
            physics = 0;
        }
    }
    if (physics != 0) {
        ps2_u128 facing;
        u8 level;
        *point = call_vector(physics, 0x40, self->local_point);
        *velocity = call_vector(physics, 0x58, self->local_velocity);
        facing = rotate(((Body *)PS2_PTR(self->last_ground))->matrix, self->local_facing);
        level = is_level(facing);
        if (level) {
            *heading = av1_fn_0037cdc8(vec_x(facing), vec_z(facing));
        } else {
            *heading = ((Character *)PS2_PTR(self->character))->heading;
        }
        *ground_turn = vec_y(rotate(((Body *)PS2_PTR(self->last_ground))->matrix, ((Body *)PS2_PTR(self->last_ground))->spin));
        *turn = *ground_turn + self->relative_turn;
        av1_fn_001f0a78(self, self->last_ground, *point, ground_velocity);
    } else {
        *point = self->last_ground_point;
        *heading = ((Character *)PS2_PTR(self->character))->heading;
        *turn = vec_y(((Character *)PS2_PTR(self->character))->spin);
        *ground_velocity = zero_vector();
        *ground_turn = 0.0f;
        if (on_ground) {
            *normal = self->local_normal;
            *velocity = self->local_velocity;
        }
    }
    return on_ground;
}
