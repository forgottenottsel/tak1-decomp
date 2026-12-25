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
    u8 pad254[0x14c];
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

typedef struct { s16 delta; s16 index; s32 fn; } Method;
typedef struct {
    Method unused_00[7];
    Method to_local_point; /* 0x38 */
    Method unused_40;
    Method velocity_at; /* 0x48 */
    Method to_local_direction; /* 0x50 */
} PhysicsMethods;
typedef struct { s32 methods; } Physics;
#define METHODS(physics) ((const PhysicsMethods *)PS2_PTR((physics)->methods))

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}
/* Vector times a 3x3 matrix. */
static __inline__ ps2_u128 rotate(const f32 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_scale(ps2_u128 v, ps2_u128 k) { PS2_VU0J_VBC(mul, x, xyzw, v, v, k); return v; }
static __inline__ f32 dot(const ps2_u128 *a, ps2_u128 b) {
    ps2_u128 products = *a;
    ps2_u128 one, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, products, b);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
static __inline__ ps2_u128 from_f32(f32 f) { ps2_u128 q; PS2_VU0J_QMTC2(q, f); return q; }
/* The part of v along the surface whose normal is n. */
static __inline__ ps2_u128 along_surface(const ps2_u128 *v, ps2_u128 n) { return vec_sub(*v, vec_scale(n, from_f32(dot(v, n)))); }
static __inline__ f32 y_difference(ps2_u128 a, ps2_u128 b) { PS2_VU0J_VBC(sub, y, y, a, a, b); return vec_y(a); }
/* Calls a virtual function that maps one vector to another. */
static __inline__ ps2_u128 call_vector(const Physics *object, const Method *method, ps2_u128 v) {
    return PS2_CALLFN(ps2_u128, (const void *, ps2_u128), method->fn)((const u8 *)object + method->delta, v);
}
/* Third row of a 3x3 matrix. */
static __inline__ ps2_u128 forward(const f32 *m) { return vec_make(m[6], m[7], m[8]); }

/* Remembers the ground the mover stands on, and its own motion in that ground's space, for the next frame. */
void func_001E72B8(Mover *self) {
    self->last_ground_point = self->ground_point;
    self->was_on_ground = self->on_ground;
    self->last_ground = self->ground;
    self->last_speed = self->speed;
    self->moved = 1;
    self->last_ground_height = self->ground_height;
    if (self->on_ground) {
        ((Character *)PS2_PTR(self->character))->flags &= 0xfffffffbU;
        self->last_ground_part = self->ground_part;
        if (self->ground != 0) {
            Body *body = (Body *)PS2_PTR(self->ground);
            const Physics *physics;
            self->relative_turn = y_difference(((Character *)PS2_PTR(self->character))->spin, rotate(body->matrix, body->spin));
            physics = (const Physics *)PS2_PTR(body->physics);
            self->local_facing = call_vector(physics, &METHODS(physics)->to_local_direction, forward(((Character *)PS2_PTR(self->character))->facing));
            self->local_point = call_vector(physics, &METHODS(physics)->to_local_point, self->last_ground_point);
            self->local_normal = call_vector(physics, &METHODS(physics)->to_local_direction, self->ground_normal);
            {
                ps2_u128 relative = call_vector(physics, &METHODS(physics)->velocity_at, self->last_ground_point);
                relative = vec_sub(((Character *)PS2_PTR(self->character))->velocity, relative);
                self->local_velocity = call_vector(physics, &METHODS(physics)->to_local_direction, along_surface(&relative, self->ground_normal));
            }
        } else {
            self->local_velocity = along_surface(&((Character *)PS2_PTR(self->character))->velocity, self->ground_normal);
            self->local_normal = self->ground_normal;
        }
    }
    if (self->walk_done) self->walk_state = 5;
    if (self->turn_done) self->turn_state = 4;
}
