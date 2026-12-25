#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y; } Vec2;

typedef struct {
    u8 pad00[0x84];
    Vec2 velocity; /* 0x84 */
    u8 pad8c[4];
    f32 heading;   /* 0x90, radians */
    u8 pad94[0x44];
    Vec2 push;     /* 0xd8 */
    u64 flags;     /* 0xe0 */
} Glider;

#define STICK_LOCKED ((u64)2)
#define STICK_LIMIT 0.8f
#define STICK_FREE 0.1f
#define SPIN_SPEED 100.0f
#define SPIN_ANGLE 40.0f /* degrees */

/* degrees in a radian */
extern "C" {
extern const f32 av1_g_0042b864;
/* radians in a degree */
extern const f32 av1_gp_0042b860;
/* the angles in degrees up to which the stick works, away from and towards the side it is held to */
extern f32 av1_gp_0042557c;
extern f32 av1_gp_00425578;
/* the strongest push */
extern f32 av1_gp_00425580;
}

static __inline__ f32 to_degrees(f32 radians) { return radians * av1_g_0042b864; }
static __inline__ f32 to_radians(f32 degrees) { return av1_gp_0042b860 * degrees; }
/* From the VU0 micro programs at 0x88 and 0xb0. */
static __inline__ f32 sine(f32 a) { f32 r; PS2_VU0J_MICRO1(r, 0x88, a); return r; }
static __inline__ f32 cosine(f32 a) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, a); return r; }

static __inline__ f32 absolute(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
static __inline__ bool stick_locked(const Glider *self) { return (self->flags & STICK_LOCKED) != 0; }
static __inline__ f32 vec2_dot(const Vec2 *a, const Vec2 *b) { return a->x * b->x + a->y * b->y; }
static __inline__ void vec2_clear(Vec2 *v) { v->x = v->y = 0.0f; }
static __inline__ void vec2_set(Vec2 *v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

/* Turns the stick into a push along the heading, unless the glider points too far away. The stick has no effect after a
 * spin until it is let go. */
extern "C" void func_001A4F18(Glider *self, f32 stick) {
    f32 degrees, lowest, highest;

    if (stick > STICK_LIMIT) stick = STICK_LIMIT;
    else if (stick < -STICK_LIMIT) stick = -STICK_LIMIT;
    stick *= 1.25f;
    if (stick_locked(self)) {
        if (absolute(stick) < STICK_FREE) self->flags &= ~STICK_LOCKED;
        else stick = 0.0f;
    }
    vec2_clear(&self->push);
    degrees = to_degrees(self->heading);
    lowest = -(stick < 0.0f ? av1_gp_0042557c : av1_gp_00425578);
    highest = stick < 0.0f ? av1_gp_00425578 : av1_gp_0042557c;
    if (lowest <= degrees && degrees <= highest) {
        f32 along;
        f32 force = stick * av1_gp_00425580;
        vec2_set(&self->push, force * cosine(self->heading), force * sine(self->heading));
        along = vec2_dot(&self->push, &self->velocity);
        if (along < av1_gp_00425580 * -0.5f) {
            vec2_clear(&self->push);
        }
        if (along < -SPIN_SPEED && to_radians(SPIN_ANGLE) < absolute(self->heading)) {
            self->flags = (self->flags & ~STICK_LOCKED) | STICK_LOCKED;
        }
    }
}
