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

extern f32 av1_fn_002d27d0(s32 path); /* its length */
extern s32 av1_fn_002d27d8(s32 path); /* whether it is closed */
extern ps2_u128 av1_fn_002d41a8(s32 path, f32 distance);
extern ps2_u128 av1_fn_002d4248(s32 path, f32 distance);

static __inline__ ps2_u128 path_position(Path *p, f32 distance) {
    return VCALL(ps2_u128, (s32, f32), p, 0x10)(SELF(p, ENTRY(p, 0x10)), distance);
}
static __inline__ ps2_u128 path_direction(Path *p, f32 distance) {
    return VCALL(ps2_u128, (s32, f32), p, 0x18)(SELF(p, ENTRY(p, 0x18)), distance);
}
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 s) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
/* The path's direction at the current distance, times `scale`. */
static __inline__ ps2_u128 plain_direction(const Rider *self, f32 scale) {
    return scaled(av1_fn_002d4248(self->path, self->distance), scale);
}
static __inline__ ps2_u128 curve_direction(const Rider *self, f32 scale) {
    return scaled(path_direction(PATH(self), self->distance), scale);
}
static __inline__ void pull_out(Rider *self, f32 dt) { VCALL(void, (s32, f32), self, 0x98)(SELF(self, ENTRY(self, 0x98)), dt); }
static __inline__ void slow_down(Rider *self, f32 dt) { VCALL(void, (s32, f32), self, 0xa0)(SELF(self, ENTRY(self, 0xa0)), dt); }
static __inline__ void back_up(Rider *self, f32 dt) { VCALL(void, (s32, f32), self, 0xa8)(SELF(self, ENTRY(self, 0xa8)), dt); }
static __inline__ void moved(Rider *self) { VCALL(void, (s32), self, 0x38)(SELF(self, ENTRY(self, 0x38))); }

enum { WAITING, FORWARD, BRAKING_AT_END, BACKWARD, BRAKING_AT_START };

/* A rider that shuttles between the ends of its path; the direction always points the way it moves. Returns 1. */
s32 func_003221D8(Rider *self, f32 dt) {
    switch (self->state) {
    case WAITING:
        self->waited += dt;
        if (self->waited > 0.0f) self->state = FORWARD;
        break;
    case FORWARD:
        pull_out(self, dt);
        self->distance += self->speed * dt;
        if (self->distance > av1_fn_002d27d0(self->path) - 0.5f) {
            if (av1_fn_002d27d8(self->path)) {
                self->distance -= av1_fn_002d27d0(self->path);
                self->wrapped = 1;
            } else {
                self->state = BRAKING_AT_END;
            }
        }
        break;
    case BRAKING_AT_END:
        slow_down(self, dt);
        self->distance += self->speed * dt;
        if (self->speed == 0.0f) self->state = BACKWARD;
        break;
    case BACKWARD:
        back_up(self, dt);
        self->distance += self->speed * dt;
        if (self->distance < 0.5f) self->state = BRAKING_AT_START;
        break;
    case BRAKING_AT_START:
        slow_down(self, dt);
        self->distance += self->speed * dt;
        if (self->speed == 0.0f) self->state = FORWARD;
        break;
    }
    if (self->is_plain) {
        self->position = av1_fn_002d41a8(self->path, self->distance);
        if (self->speed < 0.0f) self->direction = plain_direction(self, -1.0f);
        else self->direction = av1_fn_002d4248(self->path, self->distance);
    } else {
        self->position = path_position(PATH(self), self->distance);
        if (self->speed < 0.0f) self->direction = curve_direction(self, -1.0f);
        else self->direction = path_direction(PATH(self), self->distance);
    }
    moved(self);
    return 1;
}
