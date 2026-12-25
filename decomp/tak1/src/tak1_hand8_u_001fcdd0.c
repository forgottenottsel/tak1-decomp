#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x28]; s16 adjust; u8 pad2a[2]; s32 get_kind; } StateTable;
typedef struct { u8 pad0[0xc]; s32 table; } State;
typedef struct { u8 pad0[0x84]; s32 state; } Brain;
typedef struct { u8 pad0[0x2e8]; s32 anim; } Body;
typedef struct { u8 pad0[0x3e3c]; s32 brain; u8 pad3e40[8]; s32 body; } Actor;
typedef struct { u8 pad0[0xfc4]; s32 turn; f32 scale; f32 speed; s32 slide; s32 hold; s32 wait; } Motion;
typedef struct {
    s32 actor; /* Actor * */ u8 pad4[0x98]; s32 motion; /* Motion * */ u8 pada0[0x38]; s32 trail; u8 paddc[4];
    f32 speed; u8 pade4[8]; f32 rate; u8 padf0[8]; f32 timer;
} Glide;

extern void av1_fn_0010e9a0(void *a0, s32 a1);
extern void *av1_fn_00136bf0(void *a0);
extern void av1_fn_00138050(void *a0, f32 a1);
extern void av1_fn_001e71c8(void *a0);
extern f32 av1_g_0043f9bc[];

/* Kind of the actor's current state, 0 without one. */
static __inline__ s32 state_kind(Actor *actor) {
    State *state = (State *)PS2_PTR(((Brain *)PS2_PTR(actor->brain))->state);
    if (state == 0) return 0;
    return PS2_CALLFN(s32, (void *), ((StateTable *)PS2_PTR(state->table))->get_kind)((u8 *)state + ((StateTable *)PS2_PTR(state->table))->adjust);
}

/* Per-frame update of a glide: counts the timer down, sets the animation rate, trail and motion. */
void func_001FCDD0(Glide *self) {
    if (self->timer > 0.0f) self->timer -= av1_g_0043f9bc[0];
    if (((Body *)PS2_PTR(((Actor *)PS2_PTR(self->actor))->body))->anim != 0) av1_fn_00138050(av1_fn_00136bf0(PS2_PTR(((Body *)PS2_PTR(((Actor *)PS2_PTR(self->actor))->body))->anim)), self->rate);
    if (self->trail != 0) av1_fn_0010e9a0(PS2_PTR(self->trail), state_kind((Actor *)PS2_PTR(self->actor)) == 4);
    {
        Motion *motion = (Motion *)PS2_PTR(self->motion);
        motion->speed = self->speed;
        motion->scale = 1.0f;
        motion->slide = 0;
        motion->turn = 0;
    }
    {
        Motion *motion = (Motion *)PS2_PTR(self->motion);
        motion->hold = 0;
        motion->wait = 0;
    }
    av1_fn_001e71c8((Motion *)PS2_PTR(self->motion));
}
