#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x50]; Vec3 facing; u8 pad5c[4]; Vec3 from, to; } Sound;
typedef struct {
    u8 pad0[0xa4]; s32 sound; u8 pada8[0x1f8]; ps2_u128 facing; u8 pad2b0[0x210]; ps2_u128 from, to; u8 pad4e0[0x1d8];
    s32 state; u8 pad6bc[8]; u8 visible;
} Beam;

#define SOUND(self) ((Sound *)PS2_PTR((self)->sound))

extern s32 av1_fn_002dd928(void *self);
extern void av1_fn_00285668(ps2_u128 from, ps2_u128 to, s32 a2, s32 a3, s32 a4);

static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
/* Stores v in *out and returns it. */
static __inline__ Vec3 vec3_store(Vec3 *out, ps2_u128 v) {
    PS2_MMI_SW_W0(&out->x, v);
    out->y = lane_y(v);
    out->z = lane_z(v);
    return *out;
}

/* Copies one of the beam's vectors to its sound. */
static __inline__ void sound_set(Vec3 *out, ps2_u128 v) { vec3_store(out, v); }

/* Draws the beam when it is visible and, unless it is in state 2, updates it and copies its ends to the sound. */
void func_00324588(Beam *self) {
    if (self->visible) av1_fn_00285668(self->to, self->from, 0, 0, 2);
    if (self->state != 2) {
        av1_fn_002dd928(self);
        sound_set(&SOUND(self)->facing, self->facing);
        sound_set(&SOUND(self)->from, self->from);
        sound_set(&SOUND(self)->to, self->to);
    }
}
