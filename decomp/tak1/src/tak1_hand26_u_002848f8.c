#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_000[0x8c];
    f32 speed;          /* 0x08c */
    u8 pad_090[0xa0];
    f32 slow_share;     /* 0x130 */
    f32 full_speed;     /* 0x134 */
    u8 pad_138[0x38];
    f32 slow_radius;    /* 0x170 */
    f32 fade_per_unit;  /* 0x174 */
} Mover;

static __inline__ f32 root_of(f32 x) {
    f32 root;
    PS2_FPU_SQRT_S(root, x);
    return root;
}

/* Sets the speed from the squared distance: the slow speed within the radius, fading to nothing outside it. */
void func_002848F8(Mover *self, f32 distance_squared) {
    f32 radius = self->slow_radius;
    f32 share;
    if (distance_squared < radius * radius) {
        self->speed = self->slow_share * self->full_speed;
        return;
    }
    share = 1.0f - (root_of(distance_squared) - radius) * self->fade_per_unit;
    if (share < 0.0f) share = 0.0f;
    self->speed = self->slow_share * self->full_speed * share;
}
