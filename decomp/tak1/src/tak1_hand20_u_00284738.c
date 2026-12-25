#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002681f8(void *self);
extern void av1_fn_00268208(void *self);
extern u8 av1_g_0043f9b0[];     /* Clock */

typedef struct {
    u8 pad_00[0xc];
    f32 step;               /* 0x0c: seconds in this frame */
} Clock;

/* A sound that comes from a place. */
typedef struct {
    u8 pad_000[0x8c];
    f32 volume;             /* 0x08c: what is heard */
    u8 pad_090[0x80];
    s32 position;           /* 0x110: vector */
    u8 pad_114[0x1c];
    f32 loudness;           /* 0x130 */
    f32 height_fade;        /* 0x134 */
    s32 master;             /* 0x138: f32 *, a volume to share */
    f32 fade;               /* 0x13c */
    f32 fade_speed;         /* 0x140 */
    f32 fade_end;           /* 0x144 */
    s32 kind;               /* 0x148 */
    u8 pad_14c[0x1c];
    f32 height_near;        /* 0x168 */
    f32 height_scale;       /* 0x16c */
    f32 near;               /* 0x170 */
    f32 distance_scale;     /* 0x174 */
} Sound;

#define CLOCK ((const Clock *)(const void *)av1_g_0043f9b0)

static __inline__ f32 f32_sqrt(f32 x) { f32 r; PS2_FPU_SQRT_S(r, x); return r; }
static __inline__ f32 f32_abs(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
static __inline__ f32 f32_max(f32 a, f32 b) { f32 r; PS2_FPU_MAX_S(r, a, b); return r; }
static __inline__ f32 f32_min(f32 a, f32 b) { f32 r; PS2_FPU_MIN_S(r, a, b); return r; }
static __inline__ f32 vec_y_below(f32 y, ps2_u128 v) {
    ps2_u128 a, b;
    f32 r;
    PS2_VU0J_QMTC2(a, y);
    PS2_VU0J_VBC(sub, y, x, b, a, v);
    PS2_VU0J_QMFC2(r, b);
    return r;
}

static __inline__ s32 fade_done(const Sound *self) { return self->fade_speed < 0.0f ? self->fade <= self->fade_end : self->fade >= self->fade_end; }

/* Works out how loud a sound is for a listener at height `y` and a squared distance away, and moves its fade on. */
void func_00284738(Sound *self, f32 y, f32 distance_squared) {
    f32 volume;
    if (self->height_scale == 0.0f) {
        volume = 1.0f;
    } else {
        f32 height = f32_abs(vec_y_below(y, *(const ps2_u128 *)PS2_PTR(self->position)));
        volume = f32_min(f32_max(1.0f - (height - self->height_near) * self->height_scale, 0.0f), 1.0f);
    }
    if (self->kind == 1) self->height_fade = volume;
    if (distance_squared > self->near * self->near) {
        volume *= 1.0f - (f32_sqrt(distance_squared) - self->near) * self->distance_scale;
    }
    if (self->fade_speed != 0.0f) {
        self->fade += self->fade_speed * CLOCK->step;
        av1_fn_00268208(self);
        if (fade_done(self)) {
            self->fade_speed = 0.0f;
            self->fade = self->fade_end;
            if (self->fade == 0.0f) av1_fn_002681f8(self);
        }
    }
    volume *= self->fade;
    self->volume = self->loudness * volume;
    if (self->master != 0) self->volume *= *(const f32 *)PS2_PTR(self->master);
}
