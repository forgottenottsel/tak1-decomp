#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[0x14]; s32 vtable; } Path;
typedef struct {
    s32 owner; s32 path; u8 pad8[8]; f32 distance; u8 pad14[4]; f32 cruise_speed; f32 wanted_speed; f32 speed;
    f32 acceleration; f32 friction; u8 pad2c[4]; ps2_u128 direction; ps2_u128 position; u8 pad50[0x10]; f32 radius;
    u8 pad64[8]; f32 waited; s32 state; u8 wrapped; u8 at_end; u8 pad76; u8 turns_back; u8 pad78; u8 is_plain; u8 pad7a[2];
    s32 vtable;
} Rider;

/* Virtual call: table entry at byte offset `off`, `this` adjusted by the entry's delta. */
#define ENTRY(w, off) ((const VEntry *)PS2_PTR((w)->vtable + (off)))
#define SELF(w, entry) (PS2_ADDR(w) + (entry)->delta)
#define VCALL(ret, types, w, off) PS2_CALLFN(ret, types, ENTRY(w, off)->fn)
#define PATH(self) ((Path *)PS2_PTR((self)->path))

extern f32 av1_fn_0037cbc8(f32 x); /* arc cosine */

static __inline__ ps2_u128 path_position(Path *p, f32 distance) {
    return VCALL(ps2_u128, (s32, f32), p, 0x10)(SELF(p, ENTRY(p, 0x10)), distance);
}
static __inline__ ps2_u128 path_direction(Path *p, f32 distance) {
    return VCALL(ps2_u128, (s32, f32), p, 0x18)(SELF(p, ENTRY(p, 0x18)), distance);
}
static __inline__ ps2_u128 ones(void) { ps2_u128 v; PS2_VU0J_ONE(v); return v; }
static __inline__ ps2_u128 sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 p, r = ones();
    PS2_VU0J_ACC(acc);
    f32 x;
    PS2_VU0J_V3(mul, xyzw, p, a, b);
    PS2_VU0J_ADDAY_T(acc, p);
    PS2_VU0J_MADDZK_T(r, r, acc, p);
    PS2_VU0J_QMFC2(x, r);
    return x;
}
static __inline__ f32 length(ps2_u128 v) {
    ps2_u128 one = ones();
    PS2_VU0J_ACC(acc);
    f32 x;
    PS2_VU0J_V3(mul, xyzw, v, v, v);
    PS2_VU0J_ADDAY_T(acc, v);
    PS2_VU0J_MADDZK_T(v, one, acc, v);
    PS2_VU0J_QMFC2(x, v);
    PS2_FPU_SQRT_S(x, x);
    return x;
}
static __inline__ f32 arc_cosine(f32 x) {
    if (x < -1.0f) x = -1.0f;
    if (x > 1.0f) x = 1.0f;
    return av1_fn_0037cbc8(x);
}
/* Angle between two unit vectors. */
static __inline__ f32 angle_between(ps2_u128 a, ps2_u128 b) {
    f32 cosine = dot(a, b);
    if (cosine > 1.0f) cosine = 1.0f;
    else if (cosine < -1.0f) cosine = -1.0f;
    return arc_cosine(cosine);
}

typedef struct { ps2_u128 from, to; } Segment;
static __inline__ f32 segment_length(const Segment *s) {
    ps2_u128 from = s->from;
    return length(sub(s->to, from));
}

/* Whether the next step's bend is wide enough for the rider's speed and friction; slow riders always hold. */
s32 func_003224D0(const Rider *self, f32 dt) {
    Segment moved;
    f32 angle;
    f32 speed, needed, next;
    ps2_u128 direction, position, next_position, next_direction;

    if (self->is_plain || self->speed < 13.41f) return 1;
    speed = self->speed;
    needed = speed * speed / (self->friction * 9.8f) * dt;
    next = self->distance + dt * speed;
    direction = self->direction;
    position = self->position;
    next_position = path_position(PATH(self), next);
    next_direction = path_direction(PATH(self), next);
    moved.from = next_position;
    moved.to = position;
    angle = angle_between(next_direction, direction);
    return needed <= segment_length(&moved) / angle;
}
