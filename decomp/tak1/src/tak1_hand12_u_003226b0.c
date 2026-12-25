#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 owner; s32 path; u8 pad8[8]; f32 distance; u8 pad14[4]; f32 cruise_speed; f32 wanted_speed; f32 speed;
    f32 acceleration; f32 friction; u8 pad2c[4]; ps2_u128 direction; ps2_u128 position; u8 pad50[0x10]; f32 radius;
    u8 pad64[8]; f32 waited; s32 state; u8 wrapped; u8 at_end; u8 pad76; u8 turns_back; u8 pad78; u8 is_plain; u8 pad7a[2];
    s32 vtable;
} Rider;


static __inline__ s32 almost_zero(f32 v) {
    f32 size;
    PS2_FPU_ABS_S(size, v);
    return size < 1e-7f;
}

/* The rider's speed after dt: its speed moved towards the wanted one by its acceleration. */
f32 func_003226B0(const Rider *self, f32 dt) {
    f32 speed, step, wanted, next;

    if (self->is_plain) return self->wanted_speed;
    if ((u8)almost_zero(self->acceleration)) return self->speed;
    step = self->acceleration * dt;
    speed = self->speed;
    wanted = self->wanted_speed;
    if (wanted > 0.0f) {
        if (speed < wanted) {
            next = speed + step;
            speed = next > wanted ? wanted : next;
        } else if (speed > wanted) {
            next = speed - step;
            speed = next < wanted ? wanted : next;
        }
    } else if (speed > wanted) {
        next = speed - step;
        speed = next < wanted ? wanted : next;
    } else if (speed < wanted) {
        speed = wanted;
    }
    return speed;
}
