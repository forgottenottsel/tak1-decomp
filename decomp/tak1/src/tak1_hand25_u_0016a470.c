#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_002be098(void *script, s32 argument); /* an argument that is an address */
extern f32 av1_fn_002be0f8(void *script, s32 argument);   /* an argument that is a number */
extern void av1_fn_002c3a80(void *messages, s32 kind, void *data, s32 sender, void *target);
extern s32 av1_fn_00226b30(void *states, s32 state);
extern void av1_fn_001b28e0(s32 body, void *owner);
extern void av1_fn_001b28d0(s32 body, void *position);
extern u8 av1_g_004442a8[]; /* the messages */
extern s32 av1_g_0042c860;
extern s32 av1_g_0042c864;

typedef struct {
    u8 pad_00[0xc8];
    s32 owner;          /* 0xc8 */
} Script;

typedef struct {
    f32 m[3][3];
} Axes;

/* An object that can be broken. */
typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;  /* 0x40 */
    Axes axes;          /* 0x50 */
    u8 states[0x10];    /* 0x74 */
    s32 body;           /* 0x84 */
    u8 can_shake;       /* 0x88 */
    f32 shake_time;     /* 0x8c */
    f32 shake_left;     /* 0x90 */
    u8 pad_94[0x0c];
    ps2_u128 rest_position; /* 0xa0: where it was before it shook */
    Axes rest_axes;     /* 0xb0 */
} Breakable;

typedef struct {
    s32 flags;          /* 0x0000 */
    u8 pad_0004[0x3e38];
    s32 breakable;      /* 0x3e3c: Breakable */
} Target;

enum { MESSAGE_HIT = 0x30022, STATE_SHAKING = 6 };

static __inline__ void axes_copy(Axes *to, const Axes *from) {
    to->m[0][0] = from->m[0][0];
    to->m[0][1] = from->m[0][1];
    to->m[0][2] = from->m[0][2];
    to->m[1][0] = from->m[1][0];
    to->m[1][1] = from->m[1][1];
    to->m[1][2] = from->m[1][2];
    to->m[2][0] = from->m[2][0];
    to->m[2][1] = from->m[2][1];
    to->m[2][2] = from->m[2][2];
}

/* A vector from the memory of a script, which may not be aligned. */
static __inline__ ps2_u128 script_vector(const void *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED_BLOCK(v, at);
    return v;
}

static __inline__ void body_place(s32 body, ps2_u128 position) { av1_fn_001b28d0(body, &position); }

/* Starts to shake: remembers the place to go back to. */
static __inline__ void breakable_shake(Breakable *self) {
    self->shake_left = 0.0f;
    if (self->can_shake) {
        self->shake_left = self->shake_time;
        self->rest_position = self->position;
        axes_copy(&self->rest_axes, &self->axes);
    }
}

/* Script call that hits a target. Arguments: where (may be 0), how hard, and the target. */
void func_0016A470(Script *script, s32 argument) {
    f32 strength;
    const void *place = av1_fn_002be098(script, argument);
    Target *target;

    strength = av1_fn_002be0f8(script, argument);
    target = (Target *)av1_fn_002be098(script, argument);
    av1_fn_002c3a80(av1_g_004442a8, MESSAGE_HIT, &strength, script->owner, target);

    if ((target->flags & av1_g_0042c864) == av1_g_0042c860) {
        Breakable *breakable;
        s32 body;

        if (strength < 0.5f) strength = 0.5f;
        breakable = (Breakable *)PS2_PTR(target->breakable);
        if (av1_fn_00226b30(breakable->states, STATE_SHAKING)) breakable_shake(breakable);
        body = breakable->body;
        av1_fn_001b28e0(body, target);
        if (place != 0) {
            body_place(body, script_vector(place));
        } else {
            av1_fn_001b28d0(body, &breakable->position);
        }
    }
}
