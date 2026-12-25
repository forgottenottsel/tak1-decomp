#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00434b70[]; /* the current player */
extern u8 av1_g_0043f9a0[]; /* the game clock */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_000[0x100];
    Method set_light;
    u8 pad_108[0x150];
    Method light_strength;
    u8 pad_260[0x10];
    Method light_red;
    Method light_green;
    Method light_blue;
} ActorVtbl;

typedef struct {
    u8 pad_000[0x1a0];
    s32 vtbl;
} Actor;

typedef struct {
    u8 pad_00[0x10];
    s32 actor;
} Player;

typedef struct {
    u8 pad_00[0x1c];
    f32 frame_time;
} Clock;

static __inline__ Actor *player_actor(void) { return (Actor *)PS2_PTR(((Player *)(void *)av1_g_00434b70)->actor); }
static __inline__ const ActorVtbl *vtbl_of(const Actor *actor) { return (const ActorVtbl *)PS2_PTR(actor->vtbl); }
static __inline__ f32 get_light(Actor *actor, const Method *method) {
    return PS2_CALLFN(f32, (void *), method->fn)((u8 *)actor + method->delta);
}
static __inline__ void set_light(Actor *actor, f32 r, f32 g, f32 b, f32 strength) {
    const Method *method = &vtbl_of(actor)->set_light;
    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)actor + method->delta, r, g, b, strength);
}

/* How far the light may move this frame. */
static __inline__ f32 fade_step(void) { return ((const Clock *)(const void *)av1_g_0043f9a0)->frame_time * 0.2f; }

/* Fades the light on the player's actor back to its usual dim blue. */
void func_0011F420(void) {
    f32 strength = get_light(player_actor(), &vtbl_of(player_actor())->light_strength);
    f32 r = get_light(player_actor(), &vtbl_of(player_actor())->light_red);
    f32 g = get_light(player_actor(), &vtbl_of(player_actor())->light_green);
    f32 b = get_light(player_actor(), &vtbl_of(player_actor())->light_blue);
    f32 to_strength = 128.0f * (1.0f / 255.0f);
    f32 to_r = 0.0f;
    f32 to_g = 0.0f;
    f32 to_b = 96.0f * (1.0f / 255.0f);
    f32 step_a, step_r, step_g, step_b;
    step_a = fade_step();
    if (strength > to_strength) {
        strength -= step_a;
        if (strength < to_strength) strength = to_strength;
    } else if (strength < to_strength) {
        strength += step_a;
        if (strength > to_strength) strength = to_strength;
    }
    step_r = fade_step();
    if (r > to_r) {
        r -= step_r;
        if (r < to_r) r = to_r;
    } else if (r < to_r) {
        r += step_r;
        if (r > to_r) r = to_r;
    }
    step_g = fade_step();
    if (g > to_g) {
        g -= step_g;
        if (g < to_g) g = to_g;
    } else if (g < to_g) {
        g += step_g;
        if (g > to_g) g = to_g;
    }
    step_b = fade_step();
    if (b > to_b) {
        b -= step_b;
        if (b < to_b) b = to_b;
    } else if (b < to_b) {
        b += step_b;
        if (b > to_b) b = to_b;
    }
    set_light(player_actor(), r, g, b, strength);
}
