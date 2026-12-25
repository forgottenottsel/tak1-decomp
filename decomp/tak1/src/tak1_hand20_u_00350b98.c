#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[4];
    f32 height;         /* 0x04: how far particles spread */
    f32 width;          /* 0x08 */
    s32 shortest_wait;  /* 0x0c */
    s32 longest_wait;   /* 0x10 */
    f32 brightness;     /* 0x14 */
    f32 brightness_spread;
    f32 size;           /* 0x1c */
    f32 size_spread;
    f32 unk24;
    f32 unk28;
    u32 next_time;      /* 0x2c */
} Emitter;

typedef struct {
    u8 pad00[0x10];
    ps2_u128 position;  /* 0x10 */
} Place;

typedef struct {
    ps2_u128 position;
    ps2_u128 velocity;
    f32 brightness;     /* 0x20 */
    f32 size;
    f32 unk28;
    f32 unk2c;
} Particle;

extern s32 av1_fn_00331648(s32 least, s32 most); /* random whole number */
extern f32 av1_fn_003315d0(void);                /* random number from -1 to 1 */
extern f32 av1_fn_00331598(void);                /* random number from 0 to 1 */

static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ void move_by(ps2_u128 *to, ps2_u128 by) { ps2_u128 v; PS2_VU0J_V3(add, xyzw, v, *to, by); *to = v; }
static __inline__ f32 varied(f32 value, f32 spread) { return value + av1_fn_003315d0() * spread * value; }
static __inline__ f32 limited(f32 v) { PS2_FPU_MAX_S(v, v, 0.0f); PS2_FPU_MIN_S(v, v, 1.0f); return v; }

/* Fills in a new particle near the emitter's place, if it is time for the next one. */
s32 func_00350B98(Emitter *self, const Place *place, u32 now, Particle *particle) {
    f32 x, y, z;

    if (now < self->next_time) return 0;
    self->next_time = now + av1_fn_00331648(self->shortest_wait, self->longest_wait);
    particle->position = place->position;
    x = av1_fn_003315d0() * self->width;
    y = av1_fn_00331598() * self->height;
    z = av1_fn_003315d0() * self->width;
    particle->velocity = zero();
    move_by(&particle->position, vector(x, y, z));
    particle->brightness = limited(self->brightness + av1_fn_003315d0() * self->brightness_spread * self->brightness);
    particle->size = self->size + av1_fn_003315d0() * self->size_spread * self->size;
    particle->unk28 = self->unk24;
    particle->unk2c = self->unk28;
    return 1;
}
