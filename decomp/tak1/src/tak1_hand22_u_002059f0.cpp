#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { TURN = 0x03e80049, WALK = 0x03e8004a };

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { s32 pad0[3]; s32 playing; s32 pad10; } Track;
typedef struct { u8 pad0[0x108]; Track body; Track legs; u8 pad130[0x28]; s32 body_blend; s32 legs_blend; u8 pad160[8]; s32 names; } Animator;
typedef struct { u8 pad0[0x14]; s32 vtable; } Mover;
typedef struct { u8 pad0[0xa4]; s32 animator; u8 pada8[0x174]; Mover mover; u8 pad234[0x5c]; s32 busy; } Actor;
typedef struct { s32 animator; s32 actor; } Task;

#define ANIMATOR(actor) ((Animator *)PS2_PTR((actor)->animator))

extern "C" {
extern void av1_fn_001c0b90(void *actor, s32 animation, s32 blend);
extern void av1_fn_001c0bf0(void *actor, s32 animation, s32 blend);
extern void av1_fn_001c0c48(void *actor, s32 a1);
extern void av1_fn_00205f90(void *actor, void *task);
extern void av1_fn_0021f800(s32 frames);
extern void av1_fn_0021f948(void);
extern s32 av1_fn_00298c70(s32 names, s32 animation);
extern s32 av1_fn_002be8c8(s32 animator, s32 a1);
extern u32 av1_fn_002c1660(const void *track);
extern void av1_fn_002c1858(void *track, f32 speed);
extern s32 av1_fn_002c18e8(void *track);
extern s32 av1_fn_002c2848(s32 blend);
extern s32 av1_g_0042cb10;
}

static __inline__ f32 length_squared(ps2_u128 v) {
    ps2_u128 one, d, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(sum, one, acc, d);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
static __inline__ bool is_zero(f32 x) {
    PS2_FPU_ABS_S(x, x);
    return x < 1e-07f;
}
static __inline__ ps2_u128 velocity(const Actor *actor) {
    const VEntry *method = (const VEntry *)PS2_PTR(actor->mover.vtable + 0x18);
    s32 self = PS2_ADDR(&actor->mover);
    return PS2_CALLFN(ps2_u128, (s32), method->fn)(self + method->delta);
}
static __inline__ s32 body_plays(const Actor *actor, s32 animation) {
    const Animator *a = ANIMATOR(actor);
    const Track *track = &a->body;
    return track->playing == av1_fn_00298c70(a->names, animation);
}
static __inline__ s32 legs_play(const Actor *actor, s32 animation) {
    const Animator *a = ANIMATOR(actor);
    const Track *track = &a->legs;
    return track->playing == av1_fn_00298c70(a->names, animation);
}

static __inline__ s16 family(s16 id) { return id & 0xff00; }

/* Waits until the turn is over, replaced or in its fourth frame. */
static __inline__ void wait_for_turn(const Animator *own, const Actor *actor) {
    while (av1_fn_002c2848(own->body_blend) == 0 && body_plays(actor, TURN)) {
        if (av1_fn_002c1660(&ANIMATOR(actor)->body) >= 4) return;
        av1_fn_0021f800(1);
    }
}

/* Script thread: turns or walks the actor with the matching animation until the animation is replaced or done. */
extern "C" void func_002059F0(void) {
    Task *task = (Task *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_0042cb10));
    Actor *actor = (Actor *)PS2_PTR(task->actor);
    Animator *own = (Animator *)PS2_PTR(task->animator);

    if (is_zero(length_squared(velocity(actor)))) {
        if (!body_plays(actor, TURN)) {
            av1_fn_0021f800(1);
            av1_fn_001c0b90(actor, TURN, 4);
            av1_fn_002c1858(&ANIMATOR(actor)->body, 1.0f);
            wait_for_turn(own, actor);
            av1_fn_00205f90(actor, task);
            while (av1_fn_002c2848(own->body_blend) == 0 && body_plays(actor, TURN)) av1_fn_0021f800(1);
        }
    } else if (av1_fn_002c18e8(&ANIMATOR(actor)->legs) != 0 || !legs_play(actor, WALK)) {
        av1_fn_001c0bf0(actor, WALK, 4);
        av1_fn_002c1858(&ANIMATOR(actor)->legs, 1.5f);
        while (av1_fn_002c2848(own->legs_blend) == 0 && av1_fn_002c1660(&ANIMATOR(actor)->legs) < 3 && legs_play(actor, WALK))
            av1_fn_0021f800(1);
        av1_fn_0021f800(0);
        av1_fn_00205f90(actor, task);
        while (av1_fn_002c2848(own->legs_blend) == 0 && av1_fn_002c18e8(&own->legs) == 0 &&
               own->legs.playing == av1_fn_00298c70(ANIMATOR(actor)->names, WALK)) {
            s16 kind = family(av1_fn_002be8c8(actor->animator, 0));

            if (kind != 0x100 && kind != 0x300) {
                av1_fn_001c0c48(actor, -1);
                break;
            }
            av1_fn_0021f800(1);
        }
    }
    actor->busy = 0;
    av1_fn_0021f948();
}
