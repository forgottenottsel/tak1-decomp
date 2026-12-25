#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define RIPPLES 3

typedef struct {
    f32 x, z;            /* 0x00: centre */
    f32 start;           /* 0x08: time */
} Ripple;

typedef struct {
    u8 pad_000[0xf0];
    Ripple ripples[RIPPLES]; /* 0x0f0 */
    f32 rise;            /* 0x114: times */
    f32 hold;            /* 0x118 */
    f32 fall;            /* 0x11c */
    f32 speed;           /* 0x120 */
    f32 spacing;         /* 0x124 */
    f32 lead;            /* 0x128 */
    f32 height;          /* 0x12c */
    f32 length;          /* 0x130 */
    f32 phase;           /* 0x134 */
    u8 pad_138[0x1c];
    f32 time;            /* 0x154 */
} Water;

static __inline__ f32 vu0_cos(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0xb0, angle);
    return r;
}

static __inline__ f32 square_root(f32 x) {
    f32 r;
    PS2_FPU_SQRT_S(r, x);
    return r;
}

static __inline__ f32 magnitude(f32 x) {
    f32 r;
    PS2_FPU_ABS_S(r, x);
    return r;
}

static __inline__ f32 inverse(f32 x) {
    return 1.0f / x;
}

/* Strength of a ripple (0 to 1) at an age. */
static __inline__ f32 strength(const Water *self, f32 age, f32 held) {
    f32 power;
    if (age < self->rise) {
        power = age / self->rise;
    } else if (age < held) {
        power = 1.0f;
    } else {
        power = 1.0f - (age - held) / self->fall;
    }
    return power;
}

/* Height of the water at a point, from all ripples. */
f32 func_0027EEA0(const Water *self, f32 y, f32 x, f32 z) {
    f32 sum = 0.0f;
    f32 held = self->rise + self->hold;
    f32 oldest = self->time - (held + self->fall);
    const Ripple *ripple = self->ripples;
    s32 i;
    (void)y;
    for (i = 0; i < RIPPLES; i++, ripple++) {
        f32 age, power, dx, dz, at, part;
        if (ripple->start < oldest) {
            continue;
        }
        age = self->time - ripple->start;
        power = strength(self, age, held);
        dx = x - ripple->x;
        dz = z - ripple->z;
        at = (square_root(dx * dx + dz * dz) - self->speed * age + self->lead) * inverse(self->spacing);
        if (at < 0.0f || at > self->length) {
            continue;
        }
        part = at * inverse(self->length);
        sum += power * (vu0_cos(at + self->phase) * (1.0f - magnitude(part * 2.0f - 1.0f)) * self->height);
    }
    return sum;
}
