#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y; } Vec2;

typedef struct {
    u8 pad00[0x50];
    f32 max_speed;      /* 0x50 */
    f32 ramp_up_end;    /* 0x54: part of the way where full speed is reached */
    f32 ramp_down_start; /* 0x58 */
    u8 pad5c[0x10];
    f32 speed;          /* 0x6c */
    f32 radius_squared; /* 0x70: how close counts as arrived */
    f32 progress;       /* 0x74 */
    f32 duration;       /* 0x78 */
    Vec2 direction;     /* 0x7c */
    Vec2 step;          /* 0x84 */
    u8 pad8c[0xc];
    Vec2 velocity;      /* 0x98 */
    Vec2 next;          /* 0xa0 */
    u8 pada8[0x38];
    u64 flags;          /* 0xe0 */
} Mover;

#define FLAG_MOVING 4

static __inline__ f32 length_squared(const Vec2 *v) { return v->x * v->x + v->y * v->y; }
static __inline__ void scale(Vec2 *v, f32 by) {
    v->x = v->x * by;
    v->y = v->y * by;
}

static __inline__ void set_flag(u64 *flags, u64 flag, s32 on) { *flags = (*flags & ~flag) | (on ? flag : 0); }

/* Copies the velocity and fits its length to the speed, which ramps up at the start of the way and down at the end. */
void func_001A50F8(Mover *self) {
    Vec2 *velocity;
    f32 ramp, previous, squared;

    self->velocity = self->direction;
    self->next = self->step;
    if (self->duration == 0.0f) return;

    previous = self->speed;
    ramp = 1.0f;
    if (self->progress < self->ramp_up_end) {
        ramp = self->progress / self->ramp_up_end;
    } else if (self->ramp_down_start < self->progress) {
        ramp = 1.0f - (self->progress - self->ramp_down_start) / (1.0f - self->ramp_down_start);
    }
    self->speed = ramp * self->max_speed;
    velocity = &self->velocity;
    squared = length_squared(velocity);
    if (previous < self->speed && previous != 0.0f && squared != 0.0f) {
        f32 length, wanted;
        PS2_FPU_SQRT_S(length, squared);
        wanted = self->speed * (length / previous);
        scale(velocity, 1.0f / length);
        scale(velocity, wanted);
        squared = length_squared(velocity);
    }
    self->radius_squared = self->speed * self->speed * 0.694444418f;
    if (self->radius_squared < squared) set_flag(&self->flags, FLAG_MOVING, 1);
}
