#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad2; s32 fn; } Method;
typedef struct { u8 pad00[0x10]; Method start; } Methods;
typedef struct { s32 pad00; s32 methods; u8 link[0x3c]; u8 target[4]; } Mover;
typedef struct { u8 pad00[0x80]; ps2_u128 facing; u8 pad90[0x14]; s32 nodes; } Actor;
typedef struct { s32 actor; s32 pad04; u8 state[0x94]; s32 mover; } Control;

extern void av1_fn_00203a00(void *link, void *target);
extern void av1_fn_001b9458(s32 actor, void *state);
extern void av1_fn_002dcc10(s32 actor, s32 clip, s32 flags, s32 a3, s32 t0, s32 slot);
extern void av1_fn_002c1878(s32 clip, f32 speed);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern void av1_fn_002003a0(s32 mover, f32 heading);
extern void av1_fn_001d7c00(void *self);
extern void av1_fn_001d7c70(void *self);
extern void av1_fn_001b9498(s32 actor, void *first, void *second);
extern void av1_fn_001d79f8(void *self, f32 first, f32 second);

static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 minus_x(ps2_u128 v) {
    ps2_u128 d;
    f32 r;
    PS2_VU0J_VBC_VF0(sub, x, x, d, v);
    PS2_VU0J_QMFC2(r, d);
    return r;
}
static __inline__ f32 heading_of(ps2_u128 v) { return av1_fn_0037cdc8(lane_y(v), minus_x(v)); }

/* Starts the control: its mover, the three animation clips and the heading. */
void func_001D7870(Control *self) {
    Mover *mover;
    const Method *start;
    f32 first;
    f32 second;
    av1_fn_00203a00(((Mover *)PS2_PTR(self->mover))->link, ((Mover *)PS2_PTR(self->mover))->target);
    mover = (Mover *)PS2_PTR(self->mover);
    start = &((const Methods *)PS2_PTR(mover->methods))->start;
    PS2_CALLFN(void, (s32), start->fn)(PS2_ADDR(mover) + start->delta);
    av1_fn_001b9458(self->actor, self->state);
    av1_fn_002dcc10(self->actor, 0x3e80001, 0x800, 0, 0, 1);
    av1_fn_002dcc10(self->actor, 0x3e80002, 0x1800, 0, 0, 2);
    av1_fn_002c1878(((Actor *)PS2_PTR(self->actor))->nodes + 0x130, 0.5f);
    av1_fn_002dcc10(self->actor, 0x3e80005, 0x800, 0, 0, 3);
    av1_fn_002003a0(self->mover, -heading_of(((Actor *)PS2_PTR(self->actor))->facing));
    av1_fn_001d7c00(self);
    av1_fn_001d7c70(self);
    av1_fn_001b9498(self->actor, &first, &second);
    av1_fn_001d79f8(self, first, second);
}
