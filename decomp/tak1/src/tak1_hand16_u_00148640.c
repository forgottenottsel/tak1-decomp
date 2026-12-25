#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00153808(s32 shadows, s32 a1, ps2_u128 place);
extern void av1_fn_002273c0(s32 cameras, ps2_u128 place, f32 seconds, f32 size, f32 speed, f32 a5, f32 reach); /* shakes the view */
extern void av1_fn_002c3b48(void *messages, s32 message, const void *data, void *from); /* sends a message */
extern u8 av1_g_004442a8[]; /* the messages */
extern s32 av1_gp_00421f38; /* the game being played */
extern s32 av1_gp_0042820c; /* the cameras */

typedef struct {
    ps2_u128 xyzw;
} Vector;

/* What the message says about a blow on the ground. */
typedef struct {
    Vector place;
    f32 inner_radius;
    f32 outer_radius;
    f32 strength;
} Blow;

typedef struct {
    u8 pad_0000[0x8];
    f32 strength;
    f32 radius;
} BlowKind;

typedef struct {
    u8 pad_0000[0x3924];
    s32 shadows;
} Session;

typedef struct {
    u8 pad_0000[0x40];
    Vector position;
    u8 pad_0050[0x3ec];
    s32 blow;
    u8 pad_0440[0xf4];
    f32 ground;
    u8 pad_0538[0x2f];
    u8 is_over_ground;
} Actor;

/* The point with another height. */
static __inline__ ps2_u128 at_height(ps2_u128 point, f32 height) {
    f32 x, z;
    ps2_u128 result;
    PS2_MMI_W0_MOVE_NV(x, point);
    PS2_MMI_PEXTUW_Z_W2_NV(z, point);
    PS2_MMI_PEXTLW_NV(result, z, x);
    PS2_MMI_PEXTLW_NV(result, height, result);
    return result;
}

/* Hits the ground: marks the spot, tells everyone near and shakes the view. */
void func_00148640(Actor *self) {
    const BlowKind *kind = (const BlowKind *)PS2_PTR(self->blow);
    Blow blow;
    blow.place = self->position;
    blow.inner_radius = kind->radius * 0.5f;
    blow.outer_radius = kind->radius;
    blow.strength = kind->strength;
    if (self->is_over_ground) av1_fn_00153808(((const Session *)PS2_PTR(av1_gp_00421f38))->shadows, 0, at_height(blow.place.xyzw, self->ground));
    av1_fn_002c3b48(av1_g_004442a8, 0x30016, &blow, self);
    av1_fn_002273c0(av1_gp_0042820c, self->position.xyzw, 0.6f, 0.25f, 20.0f, 3.0f, 15.0f);
}
