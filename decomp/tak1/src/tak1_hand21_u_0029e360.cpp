#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;

/* A particle that moves on its own. */
typedef struct {
    u8 pad00;
    u8 kind;
    u16 flags;
    s32 id;             /* 0x04 */
    s32 pad08;
    Vec3 position;      /* 0x0c */
    Vec3 velocity;      /* 0x18 */
    Vec3 acceleration;  /* 0x24 */
    Vec3 start;         /* 0x30 */
    Vec3 end;           /* 0x3c */
    u8 pad48[0x18];
    f32 radius;         /* 0x60 */
    f32 radius_squared; /* 0x64 */
    f32 strength;       /* 0x68 */
    f32 age;            /* 0x6c */
    f32 life;           /* 0x70 */
    f32 time_left;      /* 0x74 */
    f32 delay;          /* 0x78 */
    u8 options;         /* 0x7c */
} Mover;

enum { SPHERE = 3, MOVES = 1, ACCELERATES = 2 };

extern "C" {

extern void *av1_fn_0029d6a8(u16 owner);

/* One lane of a vector as a number. */
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ void set_lanes(Vec3 *to, ps2_u128 v) {
    PS2_MMI_SW_W0(&to->x, v);
    to->y = lane_y(v);
    to->z = lane_z(v);
}
static __inline__ Vec3 to_vec3(ps2_u128 v) {
    Vec3 r;
    set_lanes(&r, v);
    return r;
}
/* Whether a vector is not zero. */
static __inline__ bool is_set(ps2_u128 v) {
    return lane_x(v) != 0.0f || lane_y(v) != 0.0f || lane_z(v) != 0.0f;
}

/* Starts a moving sphere. Returns its id, or 0. */
s32 func_0029E360(const ps2_u128 *position, const ps2_u128 *velocity, const ps2_u128 *acceleration, const ps2_u128 *start,
                  u16 flags, u8 options, u16 owner, f32 radius, f32 strength, f32 life, f32 delay) {
    Mover *self = (Mover *)av1_fn_0029d6a8(owner);

    if (!self) return 0;
    self->kind = SPHERE;
    self->flags |= 0x31;
    self->flags |= flags;
    self->position = to_vec3(*position);
    self->velocity = to_vec3(*velocity);
    self->acceleration = to_vec3(*acceleration);
    self->start = to_vec3(*start);
    self->end = to_vec3(*start);
    self->radius = radius;
    self->radius_squared = radius * radius;
    self->strength = strength;
    self->age = 0.0f;
    self->life = life;
    self->time_left = life;
    self->delay = delay;
    self->options = options;
    if (is_set(*velocity)) self->options |= MOVES;
    if (is_set(*acceleration)) self->options |= ACCELERATES;
    return self->id;
}

}
