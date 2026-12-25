#include "ps2_types.h"
#include "ps2_vu0_mmi.h"


typedef struct {
    u8 pad00[0x44];
    u16 kind;           /* 0x44 */
    f32 life;           /* 0x48 */
    s32 age;            /* 0x4c */
    ps2_u128 position;  /* 0x50 */
    ps2_u128 color;     /* 0x60 */
    f32 angle, spin;    /* 0x70: radians, per second */
    f32 size_first_ends, size_middle, size, size_first_rate, size_middle_rate;      /* 0x78 */
    f32 alpha_first_ends, alpha_middle, alpha, alpha_first_rate, alpha_middle_rate; /* 0x8c */
    s32 texture;        /* 0xa0 */
} Particle;

extern f32 av1_fn_002c5f90(void *random, f32 from, f32 to);
extern u8 av1_g_0042cdf0[8]; /* the random number state */
extern const f32 av1_g_0042b860; /* degrees to radians */

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 xz, v;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(v, y, xz);
    return v;
}

static __inline__ f32 radians(f32 degrees) { return degrees * av1_g_0042b860; }
/* Sets up a particle; its angle and spin (degrees) vary at random by the given spreads. */
void* func_00281190(Particle *self, s32 kind, const ps2_u128 *position, s32 texture, f32 life, f32 angle, f32 angle_spread, f32 spin,
                    f32 spin_spread, f32 size_first, f32 size_last, f32 size, f32 size_middle, f32 size_end, f32 alpha_first,
                    f32 alpha_last, f32 alpha, f32 alpha_middle, f32 alpha_end) {
    self->kind = (u16)kind;
    self->life = life;
    self->age = 0;
    self->texture = texture;
    self->size_first_ends = life - size_first;
    self->size_middle = life - (size_last + size_first);
    self->size = size;
    self->size_first_rate = (size_middle - size) / size_first;
    self->size_middle_rate = (size_end - size_middle) / self->size_middle;
    self->alpha_first_ends = life - alpha_first;
    self->alpha_middle = life - (alpha_last + alpha_first);
    self->alpha = alpha;
    self->alpha_first_rate = (alpha_middle - alpha) / alpha_first;
    self->alpha_middle_rate = (alpha_end - alpha_middle) / self->alpha_middle;
    self->position = *position;
    self->color = vector(0.5f, 0.5f, 0.5f);
    self->angle = angle + av1_fn_002c5f90(av1_g_0042cdf0, -angle_spread, angle_spread);
    self->spin = spin + av1_fn_002c5f90(av1_g_0042cdf0, -spin_spread, spin_spread);
    self->angle = radians(self->angle);
    self->spin = radians(self->spin);
    return self;
}
