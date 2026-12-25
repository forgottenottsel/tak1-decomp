#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad0000[0x60];
    s16 hit_offset; /* 0x60: added to the object */
    u8 pad0062[2];
    s32 hit;        /* 0x64 */
} StateMethods;

typedef struct {
    u8 pad0000[4];
    s32 methods;    /* 0x04 */
} State;

typedef struct {
    s32 type;         /* 0x000 */
    u8 pad0004[0x264];
    s32 kind;         /* 0x268 */
    u8 pad026c[0x34];
    f32 safe_time;    /* 0x2a0: no hits before it has run out */
    u8 pad02a4[0x88];
    s32 state;        /* 0x32c: index into states */
    u8 pad0330[0xfc];
    s32 states[1];    /* 0x42c */
} Actor;

typedef struct { u8 pad0000[4]; s32 mode; } Rules;
typedef struct { u8 pad0000[0x21c]; s32 rules; } Game;

#define METHODS(state) ((const StateMethods *)PS2_PTR((state)->methods))

extern s32 av1_g_0042c970[2]; /* type tag and mask of the player class */
extern s32 av1_gp_00421f38;
extern u8 av1_g_004442a8[];
extern void av1_fn_002c3a80(void *events, s32 event, s32 a2, void *from, void *to);
extern void av1_fn_002c3920(void *events, s32 event, s32 a2, void *from, void *to);

static __inline__ s32 is_type(const Actor *actor, const s32 *type) { return (actor->type & type[1]) == type[0]; }
static __inline__ s32 is_safe(const Actor *actor) { return actor->safe_time != 0.0f; }

static __inline__ void state_hit(State *state, ps2_u128 point, ps2_u128 direction, f32 damage, f32 force, s32 cause, s32 a5, s32 a6) {
    PS2_CALLFN(void, (void *, ps2_u128, ps2_u128, f32, f32, s32, s32, s32), METHODS(state)->hit)(
        (u8 *)state + METHODS(state)->hit_offset, point, direction, damage, force, cause, a5, a6);
}

/* Tells everyone that the actor was hit and passes the hit on to its current state. */
s32 func_001BDBC8(Actor *self, Actor *other, s32 cause, ps2_u128 point, ps2_u128 direction, f32 force, f32 damage) {
    void *events = av1_g_004442a8;
    u8 safe;

    av1_fn_002c3a80(events, 0x30041, 0, self, other);
    if (((const Rules *)PS2_PTR(((const Game *)PS2_PTR(av1_gp_00421f38))->rules))->mode == 1 &&
        is_type(other, av1_g_0042c970) && other->kind == 2) {
        av1_fn_002c3920(events, 0x800d6, 0, self, 0);
    }
    safe = is_safe(self);
    if (!safe) {
        state_hit((State *)PS2_PTR(self->states[self->state]), point, direction, damage, force, cause, -1, 1);
    }
    return 1;
}
